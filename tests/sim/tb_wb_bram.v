`timescale 1ns/1ps

module tb_wb_bram;
    reg clk = 0;
    reg rst = 1;

    // Wishbone signals
    reg [11:0] wb_adr_i;    // 12-bit address for 4KB BRAM
    reg [31:0] wb_dat_i;
    wire [31:0] wb_dat_o;
    reg wb_we_i;
    reg wb_cyc_i;
    reg wb_stb_i;
    reg [3:0] wb_sel_i;      // Byte select for 32-bit
    wire wb_ack_o;

    // Instantiate DUT - 4KB BRAM with 32-bit data width
    wb_bram #(
        .ADDR_WIDTH(12),     // 4KB = 2^12 bytes = 1024 32-bit words
        .DATA_WIDTH(32)
    ) dut (
        .wb_clk_i(clk),
        .wb_rst_i(rst),
        .wb_adr_i(wb_adr_i),
        .wb_dat_i(wb_dat_i),
        .wb_dat_o(wb_dat_o),
        .wb_we_i(wb_we_i),
        .wb_cyc_i(wb_cyc_i),
        .wb_stb_i(wb_stb_i),
        .wb_sel_i(wb_sel_i),
        .wb_ack_o(wb_ack_o)
    );

    // Clock generation - 100MHz
    always #5 clk = ~clk;

    // Test task: Wishbone write
    task wb_write;
        input [11:0] addr;
        input [31:0] data;
        input [3:0] sel;
        begin
            @(posedge clk);
            wb_adr_i = addr;
            wb_dat_i = data;
            wb_sel_i = sel;
            wb_we_i = 1'b1;
            wb_cyc_i = 1'b1;
            wb_stb_i = 1'b1;
            @(posedge clk);
            wait(wb_ack_o);
            @(posedge clk);
            wb_cyc_i = 1'b0;
            wb_stb_i = 1'b0;
            wb_we_i = 1'b0;
        end
    endtask

    // Test task: Wishbone read
    task wb_read;
        input [11:0] addr;
        output [31:0] data;
        begin
            @(posedge clk);
            wb_adr_i = addr;
            wb_sel_i = 4'hF;
            wb_we_i = 1'b0;
            wb_cyc_i = 1'b1;
            wb_stb_i = 1'b1;
            @(posedge clk);
            wait(wb_ack_o);
            data = wb_dat_o;
            @(posedge clk);
            wb_cyc_i = 1'b0;
            wb_stb_i = 1'b0;
        end
    endtask

    // Main test sequence
    reg [31:0] read_data;
    integer i;
    integer errors = 0;
    
    initial begin
        $dumpfile("tb_wb_bram.vcd");
        $dumpvars(0, tb_wb_bram);
        
        $display("========================================");
        $display("Starting tb_wb_bram - Wishbone BRAM Tests");
        $display("========================================");
        
        // Initialize signals
        wb_adr_i = 12'h000;
        wb_dat_i = 32'h00000000;
        wb_sel_i = 4'h0;
        wb_we_i = 1'b0;
        wb_cyc_i = 1'b0;
        wb_stb_i = 1'b0;
        
        // Reset sequence
        $display("\n[TEST 1] Reset Test");
        rst = 1'b1;
        repeat(5) @(posedge clk);
        rst = 1'b0;
        repeat(2) @(posedge clk);
        $display("  Reset complete");

        // Test 1: Basic single-word write/read
        $display("\n[TEST 2] Single Word Write/Read");
        wb_write(12'h000, 32'hDEADBEEF, 4'hF);
        $display("  Wrote 0xDEADBEEF to address 0x000");
        
        wb_read(12'h000, read_data);
        $display("  Read back: 0x%08X", read_data);
        if (read_data !== 32'hDEADBEEF) begin
            $display("  ERROR: Expected 0xDEADBEEF, got 0x%08X", read_data);
            errors = errors + 1;
        end else begin
            $display("  PASS: Data matches");
        end

        // Test 2: Multiple addresses
        $display("\n[TEST 3] Multiple Address Write/Read");
        wb_write(12'h004, 32'h12345678, 4'hF);
        wb_write(12'h008, 32'hABCDEF01, 4'hF);
        wb_write(12'h00C, 32'h55AA55AA, 4'hF);
        
        wb_read(12'h004, read_data);
        if (read_data !== 32'h12345678) begin
            $display("  ERROR at 0x004: Expected 0x12345678, got 0x%08X", read_data);
            errors = errors + 1;
        end
        
        wb_read(12'h008, read_data);
        if (read_data !== 32'hABCDEF01) begin
            $display("  ERROR at 0x008: Expected 0xABCDEF01, got 0x%08X", read_data);
            errors = errors + 1;
        end
        
        wb_read(12'h00C, read_data);
        if (read_data !== 32'h55AA55AA) begin
            $display("  ERROR at 0x00C: Expected 0x55AA55AA, got 0x%08X", read_data);
            errors = errors + 1;
        end else begin
            $display("  PASS: All addresses correct");
        end

        // Test 3: Byte enable testing
        $display("\n[TEST 4] Byte Enable Tests");
        wb_write(12'h010, 32'h00000000, 4'hF);  // Clear
        wb_write(12'h010, 32'hFF000000, 4'h1);  // Write LSB only
        wb_read(12'h010, read_data);
        if (read_data !== 32'h000000FF) begin
            $display("  ERROR: Byte enable [0] failed, got 0x%08X", read_data);
            errors = errors + 1;
        end
        
        wb_write(12'h010, 32'h00AA0000, 4'h2);  // Write byte 1
        wb_read(12'h010, read_data);
        if (read_data !== 32'h0000AAFF) begin
            $display("  ERROR: Byte enable [1] failed, got 0x%08X", read_data);
            errors = errors + 1;
        end
        
        wb_write(12'h010, 32'h0055AA00, 4'hC);  // Write upper 2 bytes
        wb_read(12'h010, read_data);
        if (read_data !== 32'h55AA AAFF) begin
            $display("  ERROR: Byte enable [3:2] failed, got 0x%08X", read_data);
            errors = errors + 1;
        end else begin
            $display("  PASS: Byte enables working correctly");
        end

        // Test 4: Sequential burst write/read
        $display("\n[TEST 5] Burst Transfer Test (16 words)");
        for (i = 0; i < 16; i = i + 1) begin
            wb_write(12'h100 + (i * 4), 32'h1000 + i, 4'hF);
        end
        $display("  Wrote 16 sequential words starting at 0x100");
        
        errors = 0;
        for (i = 0; i < 16; i = i + 1) begin
            wb_read(12'h100 + (i * 4), read_data);
            if (read_data !== (32'h1000 + i)) begin
                $display("  ERROR at word %0d: Expected 0x%08X, got 0x%08X", 
                         i, 32'h1000 + i, read_data);
                errors = errors + 1;
            end
        end
        if (errors == 0) begin
            $display("  PASS: All 16 words correct");
        end else begin
            $display("  FAIL: %0d errors in burst transfer", errors);
        end

        // Test 5: Data pattern test
        $display("\n[TEST 6] Data Pattern Verification");
        wb_write(12'h200, 32'hAAAAAAAA, 4'hF);
        wb_write(12'h204, 32'h55555555, 4'hF);
        wb_write(12'h208, 32'hFFFFFFFF, 4'hF);
        wb_write(12'h20C, 32'h00000000, 4'hF);
        
        wb_read(12'h200, read_data);
        if (read_data !== 32'hAAAAAAAA) errors = errors + 1;
        wb_read(12'h204, read_data);
        if (read_data !== 32'h55555555) errors = errors + 1;
        wb_read(12'h208, read_data);
        if (read_data !== 32'hFFFFFFFF) errors = errors + 1;
        wb_read(12'h20C, read_data);
        if (read_data !== 32'h00000000) errors = errors + 1;
        
        if (errors == 0) begin
            $display("  PASS: Pattern test passed");
        end else begin
            $display("  FAIL: Pattern test had %0d errors", errors);
        end

        // Test 6: Address boundary test
        $display("\n[TEST 7] Address Boundary Test");
        wb_write(12'hFFC, 32'hEDCBA987, 4'hF);  // Last word
        wb_read(12'hFFC, read_data);
        if (read_data !== 32'hEDCBA987) begin
            $display("  ERROR: Boundary test failed at 0xFFC");
            errors = errors + 1;
        end else begin
            $display("  PASS: Boundary address works correctly");
        end

        // Final summary
        $display("\n========================================");
        if (errors == 0) begin
            $display("ALL TESTS PASSED");
        end else begin
            $display("TESTS FAILED: %0d total errors", errors);
        end
        $display("========================================");
        
        #100;
        $finish;
    end

    // Timeout watchdog
    initial begin
        #100000;  // 100us timeout
        $display("ERROR: Simulation timeout!");
        $finish;
    end

endmodule
