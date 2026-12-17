# Hints (stop as soon as you can continue)

## Level 1

Bounding box: keep four running values (min/max of x and y). What should their starting values be?













## Level 2

For destination column i of nw, which source columns does it cover? Start is rounded down, end is rounded up.













## Level 3

`preprocess` is only glue: bbox → fit → resize into a `static uint8_t` scratch → normalize. Pass errors up.













