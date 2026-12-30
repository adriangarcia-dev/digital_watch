# Project Notes

## I2C bus scan

```c
for (uint8_t a = 1; a < 128; a++)
  if (HAL_I2C_IsDeviceReady(&hi2c1, a << 1, 2, 10) == HAL_OK)
    printf("found 0x%02X\r\n", a);
```

**Q: What does this code do?**
A: Checks every I2C address and prints the ones where a chip answers.

**Q: What is an I2C address?**
A: A 7-bit number (0–127) that identifies each chip on the bus.

**Q: How does a chip "answer"?**
A: It sends an ACK (acknowledge) when it hears its own address.

**Q: Why start at 1?**
A: Address 0 is reserved for "general call" (talk to everyone).

**Q: What does `HAL_I2C_IsDeviceReady` do?**
A: Sends an address and returns `HAL_OK` if a chip ACKs, `HAL_ERROR` if not.

**Q: What are its arguments?**
A: `&hi2c1` = which bus, `a << 1` = address, `2` = tries, `10` = timeout in ms.

**Q: Why `a << 1`?**
A: The HAL expects the 7-bit address shifted left by 1 (room for the read/write bit). `0x6A` becomes `0xD4`. Forgetting this is the #1 STM32 I2C mistake.

**Q: What does `%02X` mean?**
A: Print as uppercase hex, at least 2 digits, zero-padded (28 → `1C`).

**Q: What output should I expect?**
A: `found 0x1C` (LIS3MDL magnetometer) and `found 0x6A` (LSM6DSOX accel + gyro). Could be `0x1E` / `0x6B` depending on the board.

## Reading WHO_AM_I
 
```c
uint8_t id;
if (HAL_I2C_Mem_Read(&hi2c1, 0x6A << 1, 0x0F, I2C_MEMADD_SIZE_8BIT, &id, 1, 100) == HAL_OK)
  printf("WHO_AM_I = 0x%02X\r\n", id);
else
  printf("I2C read failed\r\n");
```
 
**Q: What does this code do?**
A: Reads the chip's ID number to prove you're talking to the right chip.
 
**Q: What is a register?**
A: A numbered 1-byte memory slot inside the chip. Some hold settings, some hold data.
 
**Q: What is WHO_AM_I?**
A: Register `0x0F`. It always holds a fixed ID. It's the standard first test of a sensor driver.
 
**Q: What IDs should I get?**
A: LSM6DSOX (`0x6A`) → `0x6C`. LIS3MDL (`0x1E`) → `0x3D`.
 
**Q: What does `HAL_I2C_Mem_Read` do on the bus?**
A: Two steps: writes "chip X, I want register Y", then reads back the byte(s).
 
**Q: What are its arguments?**
A: Bus (`&hi2c1`), chip address (`0x6A << 1`), register (`0x0F`), register size (`I2C_MEMADD_SIZE_8BIT`), where to store (`&id`), byte count (`1`), timeout in ms (`100`).
 
**Q: What does `I2C_MEMADD_SIZE_8BIT` mean?**
A: Register numbers on this chip are 1 byte. Some chips (big memories) use 2.
 
**Q: Why `&id` instead of `id`?**
A: The function must change your variable, so it needs its address (a pointer). `id` alone passes only a copy.
 
**Q: Why check for `HAL_OK`?**
A: If the read fails, `id` holds garbage. Checking tells you whether the value is real.
 
