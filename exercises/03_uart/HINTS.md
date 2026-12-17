# Hints (stop as soon as you can continue)

## Level 1

Template for changing one 2-bit field (different pin, adapt it):
```c
reg = (reg & ~(3u << (5 * 2))) | (1u << (5 * 2));   /* pin 5 = output */
```













## Level 2

Template for a bounded wait on a made-up peripheral:
```c
while (!(FOO->STATUS & FOO_READY)) {
    if (timeout-- == 0) return ST_ERR_TIMEOUT;
}
```













## Level 3

Ring: let head and tail count forever and only wrap when indexing `data`. What is head − tail, as a `uint16_t`?













