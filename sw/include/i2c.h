// i2c.h

#ifndef __I2C_H
#define __I2C_H


class I2C {
    enum {
        DVSR_REG    = 0,
        WR_REG      = 1,
        RD_REG      = 0
    };
    enum {
        I2C_START   = 0x00 << 8,
        I2C_WR      = 0x01 << 8,
        I2C_RD      = 0x02 << 8,
        I2C_STOP    = 0x03 << 8,
        I2C_RESTART = 0x04 << 8,
    };

public:
    I2C(uint32_t base_addr);
    ~I2C();
    void set_freq(int freq);
    int ready();
    void start();
    void restart();
    void stop();
    int write_byte(uint8_t data);
    int read_byte(int last);
    int read_txn(uint8_t dev, uint8_t *bytes, int num, int repeat);
    int write_txn(uint8_t dev, uint8_t *bytes, int num, int repeat);
private:
    uint32_t base_addr;
};

#endif
