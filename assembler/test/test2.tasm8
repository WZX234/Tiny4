# test.asm
start:  
    LDI R0, 3
    LDI R1, 5
    ADD R0, R1      # R0 = 8
    STORE R0, R1    # RAM[R0] = R1
    LOAD R0, R2     # R2 = RAM[R0]
    JZ done         # 若 ZF=1 跳转
    JC +2
    XOR R0, R1
done:   
    XOR R0, R0     # 清除 R0
    JZ 0