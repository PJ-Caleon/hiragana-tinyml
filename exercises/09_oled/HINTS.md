# Hints (stop as soon as you can continue)

## Level 1

I2C master write order: START → wait SB → address → wait ADDR → read SR2 → (wait TXE → write DR) for each byte → wait BTF → STOP.













## Level 2

Init commands come from the datasheet’s application-note flow. Include charge pump `8D 14`, finish with `AF`.













## Level 3

Pixel (x, y): which of the 8 pages, and which bit inside the byte?













