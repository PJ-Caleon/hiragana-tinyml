# Host tests use gcc; firmware uses arm-none-eabi-gcc. Run `make help`.
CC      ?= gcc
CROSS   ?= arm-none-eabi-
ARMCC   := $(CROSS)gcc
PY      ?= python3
B       := build
EXDIRS  := $(sort $(wildcard exercises/*))
INC     := -Ifirmware/inc -Ifirmware/runtime -Ifirmware/model $(addprefix -I,$(EXDIRS))
HOSTCF  := -std=c11 -g -Wall -Wextra -Wno-unused-parameter $(INC) -Ithird_party/unity \
           -fsanitize=address,undefined
UNITY   := third_party/unity/unity.c
EXSRC    = $(foreach n,$(1),$(foreach f,$(wildcard exercises/$(n)_*/*.c),$(if $(filter test_%,$(notdir $(f))),,$(f))))

# which exercises each test needs (so a typo elsewhere does not break it)
DEPS_01 := 01
DEPS_02 := 01 02
DEPS_03 := 03
DEPS_04 := 04
DEPS_05 := 01 02 05
DEPS_06 := 06
DEPS_07 := 06 07
DEPS_08 := 08
DEPS_09 := 09
DEPS_10 := 01 02 04 05 06 07 08 10
ALL     := 01 02 03 04 05 06 07 08 09 10
FONT    := firmware/src/font_data.c
RT      := firmware/runtime/nn.c

.PHONY: help test test-unit test-integration test-runtime firmware flash debug size stack clean \
        preprocess-lib data train evaluate quantize export verify font FORCE
help:
	@echo "make test [EX=03] | test-unit | test-integration | test-runtime"
	@echo "make firmware | size | stack | flash | debug | clean"
	@echo "make data IMAGES=path (or ETL=path, SYNTHETIC=1) | train | evaluate | quantize | export | verify"

$(B)/test/%: FORCE
	@mkdir -p $(@D)
	@$(CC) $(HOSTCF) -o $@ $(wildcard exercises/$*_*/test_*.c) $(call EXSRC,$(DEPS_$*)) $(RT) $(FONT) $(UNITY) -lm

define run_tests
	@fail=""; for n in $(1); do echo "== exercise $$n"; \
	  { $(MAKE) -s $(B)/test/$$n && timeout 20 $(B)/test/$$n; } || fail="$$fail $$n"; done; \
	 if [ -n "$$fail" ]; then echo "NOT PASSING:$$fail"; exit 1; else echo "ALL PASS"; fi
endef

test:
	$(call run_tests,$(if $(EX),$(EX),$(ALL)))
test-unit:
	$(call run_tests,01 02 03 04 05 06 07 08 09)
test-integration:
	$(call run_tests,10)
	$(PY) -m unittest discover -s tests/integration -v

test-runtime:       # provided infrastructure: passes out of the box
	@mkdir -p $(B)/test
	$(CC) $(HOSTCF) -o $(B)/test/runtime tests/unit/test_nn_runtime.c $(RT) $(UNITY)
	$(B)/test/runtime

# ---------------- firmware ----------------
CPU     := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
FWCF    := $(CPU) -std=c11 -Os -g -Wall -Wextra -Wno-unused-parameter -ffunction-sections \
           -fdata-sections -fstack-usage -Wvla $(INC)
FWLD    := $(CPU) -T firmware/linker/stm32f401cc.ld -nostartfiles --specs=nano.specs \
           --specs=nosys.specs -Wl,--wrap=malloc,--wrap=_malloc_r,--wrap=_realloc_r,--wrap=calloc,--wrap=realloc,--wrap=_sbrk,--gc-sections,-u,g_model,-Map=$(B)/fw/app.map
FWSRC   := firmware/startup/startup.c $(wildcard firmware/src/*.c) $(RT) \
           firmware/model/model_data.c $(call EXSRC,$(ALL))
FWOBJ   := $(patsubst %.c,$(B)/fw/%.o,$(FWSRC))
ELF     := $(B)/fw/app.elf

$(B)/fw/%.o: %.c
	@mkdir -p $(@D)
	$(ARMCC) $(FWCF) -MMD -MP -c $< -o $@
$(B)/fw/firmware/runtime/nn.o: FWCF += -O3
-include $(FWOBJ:.o=.d)

$(ELF): $(FWOBJ) firmware/linker/stm32f401cc.ld
	$(ARMCC) $(FWLD) $(FWOBJ) -lm -o $@ || { echo "Undefined __wrap_malloc/_sbrk above means something uses the heap (snprintf? printf?)"; exit 1; }
	@if $(CROSS)nm $@ | grep -wE 'malloc|_malloc_r|calloc|_calloc_r|realloc|_realloc_r|_sbrk'; \
	  then echo "ERROR: heap symbol linked"; rm $@; exit 1; fi

firmware: $(ELF)
	$(CROSS)objcopy -O binary $(ELF) $(B)/fw/app.bin
	$(CROSS)size $(ELF)
size: $(ELF)
	$(CROSS)size -A $(ELF)
	$(CROSS)nm --size-sort -S -r $(ELF) | head -15
stack: $(ELF)
	@cat $$(find $(B)/fw -name '*.su') | sort -k2 -nr | head -15

OCD := -f interface/stlink.cfg -f target/stm32f4x.cfg
flash: $(ELF)
	openocd $(OCD) -c 'program $(ELF) verify reset exit'
debug: $(ELF)
	$(CROSS)gdb $(ELF) -ex 'target extended-remote | openocd $(OCD) -c "gdb_port pipe; log_output build/openocd.log"' -ex load

# ---------------- training (PC) ----------------
S := training/scripts
preprocess-lib:
	@mkdir -p $(B)
	$(CC) -std=c11 -O2 -shared -fPIC $(INC) $(call EXSRC,01 02 05) -o $(B)/libpreprocess.so
data: preprocess-lib
	@test -n "$(IMAGES)$(ETL)$(SYNTHETIC)" || { echo "use: make data IMAGES=dir   (or ETL=dir, or SYNTHETIC=1)"; exit 1; }
	$(PY) $(S)/prepare_dataset.py $(if $(IMAGES),--images "$(IMAGES)",$(if $(ETL),--etl $(ETL),--synthetic $(if $(FONT_FILE),--font $(FONT_FILE))))
train:
	$(PY) $(S)/train.py
evaluate:
	$(PY) $(S)/evaluate.py $(if $(INT8),--int8)
quantize:
	$(PY) $(S)/quantize.py
export:
	$(PY) $(S)/export_model.py
verify:
	$(PY) $(S)/verify_model.py
font:
	$(PY) tools/gen_font.py

clean:
	rm -rf $(B)
