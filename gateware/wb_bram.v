// SPDX-License-Identifier: MIT
// wb_bram.v - Wishbone BRAM Slave
// Simple block RAM-based Wishbone slave for testing burst and FIFO modes
//
// Features:
// - Single-cycle read/write access
// - Configurable address and data width
// - Inferred BRAM for efficient synthesis
// - Standard Wishbone Servant (Slave) interface
//
// Parameters:
//   ADDR_WIDTH - Number of address bits (default 10 = 1KB)
//   DATA_WIDTH - Data bus width (default 32)
//
// Memory Map Example:
//   ADDR_WIDTH=10, DATA_WIDTH=32 -> 1024 bytes (256 words)
//   ADDR_WIDTH=12, DATA_WIDTH=32 -> 4096 bytes (1024 words)

module wb_bram #(
    parameter ADDR_WIDTH = 10,  // Word address width: 10 bits = 1024 words = 4KB
    parameter DATA_WIDTH = 32
) (
    // Wishbone interface
    input  wire                     clk,
    input  wire                     rst,
    input  wire                     wb_cyc_i,
    input  wire                     wb_stb_i,
    input  wire                     wb_we_i,
    input  wire [ADDR_WIDTH-1:0]    wb_adr_i,
    input  wire [DATA_WIDTH-1:0]    wb_dat_i,
    input  wire [DATA_WIDTH/8-1:0]  wb_sel_i,
    output reg  [DATA_WIDTH-1:0]    wb_dat_o,
    output reg                      wb_ack_o
);

    // Calculate memory depth (number of words) - ADDR_WIDTH is word address bits
    localparam MEM_DEPTH = (1 << ADDR_WIDTH);
    
    // BRAM storage - synthesizer will infer block RAM
    reg [DATA_WIDTH-1:0] mem [0:MEM_DEPTH-1];
    
    // Wishbone transaction active
    wire wb_valid = wb_cyc_i & wb_stb_i;
    
    // Single-cycle ACK for all accesses
    always @(posedge clk) begin
        if (rst) begin
            wb_ack_o <= 1'b0;
        end else begin
            wb_ack_o <= wb_valid & ~wb_ack_o;
        end
    end
    
    // Use address directly as word address (Wishbone bridge already provides word addresses)
    wire [$clog2(MEM_DEPTH)-1:0] word_addr = wb_adr_i[$clog2(MEM_DEPTH)-1:0];
    
    // Write operation with byte enables
    integer i;
    always @(posedge clk) begin
        if (wb_valid & wb_we_i & ~wb_ack_o) begin
            for (i = 0; i < DATA_WIDTH/8; i = i + 1) begin
                if (wb_sel_i[i]) begin
                    mem[word_addr][i*8 +: 8] <= wb_dat_i[i*8 +: 8];
                end
            end
        end
    end
    
    // Read operation - registered output for proper BRAM inference
    always @(posedge clk) begin
        if (wb_valid & ~wb_we_i & ~wb_ack_o) begin
            wb_dat_o <= mem[word_addr];
        end
    end
    
    // Initialize memory to zero (helps with simulation)
    integer j;
    initial begin
        for (j = 0; j < MEM_DEPTH; j = j + 1) begin
            mem[j] = {DATA_WIDTH{1'b0}};
        end
        wb_dat_o = {DATA_WIDTH{1'b0}};
        wb_ack_o = 1'b0;
    end

endmodule
