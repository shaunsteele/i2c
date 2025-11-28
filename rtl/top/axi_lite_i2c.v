// axi_lite_i2c.v

`default_nettype none

module axi_lite_i2c #(
    parameter integer ADDRESS_WIDTH = 32,
    parameter integer DATA_WIDTH = 32
) (
    /* AXI-Lite Interface */
    // clock and reset
    input wire aclk,
    input wire aresetn,

    // write address channel
    input  wire                     s_axi_awvalid,
    output wire                     s_axi_awready,
    input  wire [ADDRESS_WIDTH-1:0] s_axi_awaddr,
    input  wire [              1:0] s_axi_awprot,

    // write data channel
    input  wire                    s_axi_wvalid,
    output wire                    s_axi_wready,
    input  wire [  DATA_WIDTH-1:0] s_axi_wdata,
    input  wire [DATA_WIDTH / 8:0] s_axi_wstrb,

    // write response channel
    output wire       s_axi_bvalid,
    input  wire       s_axi_bready,
    output wire [1:0] s_axi_bresp,

    // read address channel
    input  wire                     s_axi_arvalid,
    output wire                     s_axi_arready,
    input  wire [ADDRESS_WIDTH-1:0] s_axi_araddr,
    input  wire [              1:0] s_axi_arprot,

    // read data channel
    output wire                  s_axi_rvalid,
    input  wire                  s_axi_rready,
    output wire [DATA_WIDTH-1:0] s_axi_rdata,
    output wire [           1:0] s_axi_rresp,

    /* I2C PHY Interface*/
    output tri scl_o,
    inout  tri sda_io
);

endmodule
