// i2c.cpp

#include <inttypes.h>
#include "config.h"
#include "io_utils.h"
#include "i2c.h"

I2C::I2C(uint32_t base_addr) {
    this->base_addr = base_addr;
    set_freq(100000);
}

I2C::~I2C() { }

void I2C::set_freq(int freq) {
    uint32_t dvsr;
    dvsr = (uint32_t) (SYS_CLK_FREQ / freq / 4);
    io_write(base_addr, DVSR_REG, dvsr);
}

int I2C::ready() {
    return ((int) (io_read(base_addr, RD_REG) >> 8) & 0x01);
}

void I2C::start() {
    while (!ready());
    io_write(base_addr, WR_REG, I2C_START);
}

void I2C::restart() {
    while (!ready());
    io_write(base_addr, WR_REG, I2C_RESTART);
}

void I2C::stop() {
    while (!ready());
    io_write(base_addr, WR_REG, I2C_STOP);
}

int I2C::write_byte(uint8_t data) {
    int ack, acc_data;

    acc_data = data | I2C_WR;
    while (!ready());
    io_write(base_addr, WR_REG, acc_data);
    while (!ready());
    ack = (io_read(base_addr, RD_REG) & 0x0200) >> 9;
    if (ack == 0)
        return 0;
    else
        return -1;
}

int I2C::write_txn(uint8_t dev, uint8_t *bytes, int num, int rstrt) {
    uint8_t dev_byte;
    int ack1, ack;

    dev_byte = dev << 1;    // LSB=0 for i2c write
    start();
    ack = write_byte(dev_byte); // send device id/write
    for (int i=0; i< num; i++) {
        ack1 = write_byte(*bytes);
        ack = ack + ack1;
        bytes++;
    }
    if (rstrt)
        restart();
    else
        stop();
    
    return ack;
}

int I2C::read_byte(int last) {
    int acc_data;
    
    acc_data = last | I2C_RD;
    while (!ready());
    io_write(base_addr, WR_REG, acc_data);
    while (!ready());
    return io_read(base_addr, RD_REG) & 0x00FF;
}

int I2C::read_txn(uint8_t dev, uint8_t *bytes, int num, int rstrt) {
    uint8_t dev_byte;
    int ack1;

    dev_byte = (dev << 1) | 0x01;   // LSB=1 for i2c read
    start();
    ack1 = write_byte(dev_byte);    // send device id/read
    for (int i=0; i< (num-1); i++) {
        *bytes = read_byte(0);
        bytes++;
    }
    *bytes = read_byte(1);  // last byte in read cycle
    if (rstrt)
        restart();
    else
        stop();
    return ack1;
}
