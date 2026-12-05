#include <cstdint>
#include <cstdio>
#include <iostream>

uint32_t get_opcode(uint32_t inst) {
    return inst & 0x7F;
}

uint32_t get_rd(uint32_t inst){
    return ( inst >> 7 ) & 0x1F;
}

uint32_t get_rs1(uint32_t inst){
    return (inst >> 15 ) & 0x1F;
}

uint32_t get_funct3(uint32_t inst){
    return ( inst >> 12 ) & 0x7;
}

uint32_t get_rs2(uint32_t inst){
    return (inst >> 20) & 0x1F;
} 

uint32_t get_funct7(uint32_t inst){
    return (inst >> 25);
}



// I 포맷 즉시값: 31~20번 비트(12칸), 부호 있는 수
int32_t get_imm(uint32_t inst){
    uint32_t v = inst >>20;
    if (v & 0x800) {
       return (int32_t)v-4096;
    }
        return v;
    
   
    }

char get_format(uint32_t opcode){
    switch (opcode) {
        case 0x33: return 'R';
        case 0x13: 
        case 0x03: 
        case 0x67: 
        case 0x73:
        return 'I';
        case 0x23: return 'S';
        case 0x63: return 'B';
        case 0x37:
        case 0x17: return 'U';
        case 0x6F: return 'J';
        default: return '?';


    }
}

void print_asm(uint32_t inst){
    uint32_t opcode = get_opcode(inst);
    uint32_t rd = get_rd(inst);
    uint32_t f3 = get_funct3(inst);
    uint32_t rs1 = get_rs1(inst);
    uint32_t rs2 = get_rs2(inst);
    uint32_t f7 = get_funct7(inst);
    int32_t imm = get_imm(inst);

    switch (opcode) {
        case 0x33:
           if (f3 == 0 && f7 == 0x00) {
            printf("add x%u, x%u, x%u\n", rd ,rs1, rs2);
           }
           
           else if (f3 == 0 && f7 ==0x20){
            printf("sub x%u, x%u, x%u\n", rd, rs1, rs2 );
           }

           else {
            printf("unknown\n");
           }

           break;
        case 0x13:
           if (f3 == 0) {
            printf("addi x%u, x%u, %d\n", rd, rs1 , imm );
           }
           else{
            printf("unknown\n");
           }
           break;
        case 0x03:
           if (f3 == 2) {
            printf("lw x%u, %d(x%u)\n", rd, imm, rs1 ); 
           }
           else{
            printf("unknown\n");
           }
           break;
        default:
            printf("unknown\n");
    }
}








int main(){
    uint32_t inst;
    while (std::cin >> std::hex >> inst) {
        printf("inst   = 0x%08X\n", inst);
        printf("opcode = 0x%02X\n", get_opcode(inst));
        printf("rd     = x%u\n", get_rd(inst));
        printf("funct3 = %u\n", get_funct3(inst));
        printf("rs1    = x%u\n", get_rs1(inst));
        printf("rs2    = x%u\n", get_rs2(inst));
        printf("funct7 = 0x%02X\n",get_funct7(inst));
        printf("imm_i  = %d\n", get_imm(inst));
        printf("format  = %c\n", get_format(get_opcode(inst)));
        printf("asm   = ");
        print_asm(inst);
        printf("---\n");

    }
    return 0;
}