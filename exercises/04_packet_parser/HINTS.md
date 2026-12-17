# Hints (stop as soon as you can continue)

## Level 1

Draw the states on paper, one per field. `parser_t.state` holds where you are; `index` counts payload bytes.













## Level 2

CRC-16/CCITT-FALSE: polynomial 0x1021, initial 0xFFFF, MSB first, no final XOR. Search “CRC CCITT-FALSE bitwise C”.













## Level 3

Template for a different 2-byte header:
```c
case WAIT_A: if (b == 'O') s = WAIT_B; break;
case WAIT_B: s = (b == 'K') ? BODY : (b == 'O') ? WAIT_B : WAIT_A; break;
```













