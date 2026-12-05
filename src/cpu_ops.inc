// Generated from MAME, copyright Olivier Galibert. SPDX-License-Identifier: BSD-3-Clause

enum { CPU_RESET=1253, CPU_MICRO_COUNT=1262 };
static const uint16_t decode[256]={
    0, 11, 18, 24, 33, 37, 41, 47, 53, 57, 60, 63, 66, 71, 76, 83,
    90, 96, 18, 103, 112, 117, 122, 129, 136, 139, 145, 148, 156, 162, 168, 176,
    184, 191, 18, 198, 207, 211, 215, 221, 227, 232, 235, 63, 238, 243, 248, 255,
    262, 268, 18, 275, 112, 284, 289, 296, 303, 306, 145, 312, 156, 320, 326, 334,
    342, 349, 18, 356, 33, 365, 369, 375, 381, 385, 388, 391, 394, 398, 403, 410,
    417, 423, 18, 430, 112, 439, 444, 451, 458, 461, 145, 467, 156, 475, 481, 489,
    497, 504, 18, 511, 33, 520, 524, 530, 536, 541, 544, 547, 550, 556, 561, 568,
    575, 581, 18, 588, 112, 597, 602, 609, 616, 619, 145, 625, 156, 633, 639, 647,
    655, 658, 655, 665, 672, 676, 680, 684, 688, 655, 691, 694, 697, 702, 707, 712,
    717, 723, 18, 730, 737, 742, 747, 752, 757, 760, 766, 769, 775, 781, 787, 793,
    799, 802, 809, 812, 819, 823, 827, 831, 835, 838, 841, 844, 847, 852, 857, 862,
    867, 873, 18, 880, 887, 892, 897, 902, 907, 910, 916, 919, 925, 931, 937, 943,
    949, 952, 655, 959, 968, 972, 976, 982, 988, 991, 994, 997, 1000, 1005, 1010, 1017,
    1024, 1030, 18, 1037, 112, 1046, 1051, 1058, 1065, 1068, 145, 1074, 156, 1082, 1088, 1096,
    1104, 1107, 655, 1114, 1123, 1127, 1131, 1137, 1143, 1146, 145, 1146, 1149, 1154, 1159, 1166,
    1173, 1179, 18, 1186, 112, 1195, 1200, 1207, 1214, 1217, 145, 1223, 156, 1231, 1237, 1245
};
// Execute bus cycles within an interval of constant IRQ level.
static GAM8_NOINLINE void cpu_accesses(machine_t *m, unsigned budget, bool irq)
{
    if (!budget)
        return;
    cpu_t *c=&m->cpu;
    unsigned micro=c->micro;
    for (;;) {
        switch (micro) {
        case 0: /* brk_imp */
            if(c->irq_taken) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,c->PC);
            ACCESS_END(1);
        case 1:;
            } else {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,c->PC);
            ACCESS_END(2);
        case 2:;
                c->PC++;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->SP, c->PC >> 8);
            ACCESS_END(3);
        case 3:;
            c->SP=set_l(c->SP,c->SP-1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->SP, c->PC);
            ACCESS_END(4);
        case 4:;
            c->SP=set_l(c->SP,c->SP-1);
            c->TMP = c->nmi_pending;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->SP, c->irq_taken ? c->P & ~F_B : c->P);
            ACCESS_END(5);
        case 5:;
            c->SP=set_l(c->SP,c->SP-1);
            if(c->TMP) {
                    (void)0;
            ACCESS_BEGIN();
                c->PC = read_bus(m,0xfffa);
            ACCESS_END(6);
        case 6:;
            ACCESS_BEGIN();
                c->PC = set_h(c->PC, read_bus(m,0xfffb));
            ACCESS_END(7);
        case 7:;
                c->nmi_pending = false;
            } else {
                if(c->irq_taken)
                    (void)0;
            ACCESS_BEGIN();
                c->PC = read_bus(m,0xfffe);
            ACCESS_END(8);
        case 8:;
            ACCESS_BEGIN();
                c->PC = set_h(c->PC, read_bus(m,0xffff));
            ACCESS_END(9);
        case 9:;
            }
            c->irq_taken = false;
            c->P |= F_I; // Do *not* move after the prefetch
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(10);
        case 10:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 11: /* ora_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(12);
        case 12:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(13);
        case 13:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(14);
        case 14:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(15);
        case 15:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(16);
        case 16:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(17);
        case 17:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 18: /* kil_non */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(19);
        case 19:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,0xffff);
            ACCESS_END(20);
        case 20:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,0xfffe);
            ACCESS_END(21);
        case 21:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,0xfffe);
            ACCESS_END(22);
        case 22:;
            for(;;) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,0xffff);
            ACCESS_END(23);
        case 23:;
            }
            break;
        case 24: /* slo_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(25);
        case 25:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(26);
        case 26:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(27);
        case 27:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(28);
        case 28:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(29);
        case 29:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(30);
        case 30:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(31);
        case 31:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(32);
        case 32:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 33: /* nop_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(34);
        case 34:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(35);
        case 35:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(36);
        case 36:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 37: /* ora_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(38);
        case 38:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(39);
        case 39:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(40);
        case 40:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 41: /* asl_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(42);
        case 42:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(43);
        case 43:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(44);
        case 44:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(45);
        case 45:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(46);
        case 46:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 47: /* slo_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(48);
        case 48:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(49);
        case 49:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(50);
        case 50:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(51);
        case 51:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(52);
        case 52:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 53: /* php_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(54);
        case 54:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->SP, c->P);
            ACCESS_END(55);
        case 55:;
            c->SP=set_l(c->SP,c->SP-1);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(56);
        case 56:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 57: /* ora_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(58);
        case 58:;
            c->PC++;
            c->A |= c->TMP;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(59);
        case 59:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 60: /* asl_acc */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(61);
        case 61:;
            c->A = do_asl(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(62);
        case 62:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 63: /* anc_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(64);
        case 64:;
            c->PC++;
            c->A &= c->TMP;
            set_nz(c, c->A);
            if(c->A & 0x80)
                c->P |= F_C;
            else
                c->P &= ~F_C;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(65);
        case 65:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 66: /* nop_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(67);
        case 67:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(68);
        case 68:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(69);
        case 69:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(70);
        case 70:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 71: /* ora_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(72);
        case 72:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(73);
        case 73:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(74);
        case 74:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(75);
        case 75:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 76: /* asl_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(77);
        case 77:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(78);
        case 78:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(79);
        case 79:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(80);
        case 80:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(81);
        case 81:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(82);
        case 82:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 83: /* slo_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(84);
        case 84:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(85);
        case 85:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(86);
        case 86:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(87);
        case 87:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(88);
        case 88:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(89);
        case 89:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 90: /* bpl_rel */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(91);
        case 91:;
            c->PC++;
            if(!(c->P & F_N)) {
                if(page_changing(c->PC, (int8_t)(c->TMP))) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,c->PC);
            ACCESS_END(92);
        case 92:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,set_l(c->PC, c->PC+(int8_t)(c->TMP)));
            ACCESS_END(93);
        case 93:;
                } else {
            ACCESS_BEGIN();
                    read_bus(m,c->PC);
            ACCESS_END(94);
        case 94:;
                }
                c->PC += (int8_t)(c->TMP);
            }
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(95);
        case 95:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 96: /* ora_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(97);
        case 97:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(98);
        case 98:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(99);
        case 99:;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(100);
        case 100:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP+c->Y);
            ACCESS_END(101);
        case 101:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(102);
        case 102:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 103: /* slo_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(104);
        case 104:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(105);
        case 105:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(106);
        case 106:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(107);
        case 107:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(108);
        case 108:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(109);
        case 109:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(110);
        case 110:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(111);
        case 111:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 112: /* nop_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(113);
        case 113:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(114);
        case 114:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(115);
        case 115:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(116);
        case 116:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 117: /* ora_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(118);
        case 118:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(119);
        case 119:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(120);
        case 120:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(121);
        case 121:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 122: /* asl_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(123);
        case 123:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(124);
        case 124:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(125);
        case 125:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(126);
        case 126:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(127);
        case 127:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(128);
        case 128:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 129: /* slo_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(130);
        case 130:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(131);
        case 131:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(132);
        case 132:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(133);
        case 133:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(134);
        case 134:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(135);
        case 135:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 136: /* clc_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(137);
        case 137:;
            c->P &= ~F_C;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(138);
        case 138:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 139: /* ora_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(140);
        case 140:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(141);
        case 141:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(142);
        case 142:;
            }
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(143);
        case 143:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(144);
        case 144:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 145: /* nop_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(146);
        case 146:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(147);
        case 147:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 148: /* slo_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(149);
        case 149:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(150);
        case 150:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(151);
        case 151:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(152);
        case 152:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(153);
        case 153:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(154);
        case 154:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(155);
        case 155:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 156: /* nop_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(157);
        case 157:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(158);
        case 158:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(159);
        case 159:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP + c->X);
            ACCESS_END(160);
        case 160:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(161);
        case 161:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 162: /* ora_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(163);
        case 163:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(164);
        case 164:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(165);
        case 165:;
            }
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(166);
        case 166:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(167);
        case 167:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 168: /* asl_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(169);
        case 169:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(170);
        case 170:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(171);
        case 171:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(172);
        case 172:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(173);
        case 173:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(174);
        case 174:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(175);
        case 175:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 176: /* slo_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(177);
        case 177:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(178);
        case 178:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(179);
        case 179:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(180);
        case 180:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(181);
        case 181:;
            c->TMP2 = do_asl(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(182);
        case 182:;
            c->A |= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(183);
        case 183:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 184: /* jsr_adr */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(185);
        case 185:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->SP);
            ACCESS_END(186);
        case 186:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->SP, c->PC>>8);
            ACCESS_END(187);
        case 187:;
            c->SP=set_l(c->SP,c->SP-1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->SP, c->PC);
            ACCESS_END(188);
        case 188:;
            c->SP=set_l(c->SP,c->SP-1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(189);
        case 189:;
            c->PC = c->TMP;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(190);
        case 190:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 191: /* and_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(192);
        case 192:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(193);
        case 193:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(194);
        case 194:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(195);
        case 195:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(196);
        case 196:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(197);
        case 197:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 198: /* rla_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(199);
        case 199:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(200);
        case 200:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(201);
        case 201:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(202);
        case 202:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(203);
        case 203:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(204);
        case 204:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(205);
        case 205:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(206);
        case 206:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 207: /* bit_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(208);
        case 208:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(209);
        case 209:;
            do_bit(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(210);
        case 210:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 211: /* and_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(212);
        case 212:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(213);
        case 213:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(214);
        case 214:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 215: /* rol_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(216);
        case 216:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(217);
        case 217:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(218);
        case 218:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(219);
        case 219:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(220);
        case 220:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 221: /* rla_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(222);
        case 222:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(223);
        case 223:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(224);
        case 224:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(225);
        case 225:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(226);
        case 226:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 227: /* plp_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(228);
        case 228:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->SP);
            ACCESS_END(229);
        case 229:;
            c->SP=set_l(c->SP,c->SP+1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->SP) | (F_B|F_E);
            ACCESS_END(230);
        case 230:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(231);
        case 231:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            c->P = c->TMP; // Do *not* move it before the prefetch
            break;
        case 232: /* and_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(233);
        case 233:;
            c->PC++;
            c->A &= c->TMP;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(234);
        case 234:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 235: /* rol_acc */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(236);
        case 236:;
            c->A = do_rol(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(237);
        case 237:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 238: /* bit_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(239);
        case 239:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(240);
        case 240:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(241);
        case 241:;
            do_bit(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(242);
        case 242:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 243: /* and_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(244);
        case 244:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(245);
        case 245:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(246);
        case 246:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(247);
        case 247:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 248: /* rol_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(249);
        case 249:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(250);
        case 250:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(251);
        case 251:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(252);
        case 252:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(253);
        case 253:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(254);
        case 254:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 255: /* rla_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(256);
        case 256:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(257);
        case 257:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(258);
        case 258:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(259);
        case 259:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(260);
        case 260:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(261);
        case 261:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 262: /* bmi_rel */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(263);
        case 263:;
            c->PC++;
            if(c->P & F_N) {
                if(page_changing(c->PC, (int8_t)(c->TMP))) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,c->PC);
            ACCESS_END(264);
        case 264:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,set_l(c->PC, c->PC+(int8_t)(c->TMP)));
            ACCESS_END(265);
        case 265:;
                } else {
            ACCESS_BEGIN();
                    read_bus(m,c->PC);
            ACCESS_END(266);
        case 266:;
                }
                c->PC += (int8_t)(c->TMP);
            }
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(267);
        case 267:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 268: /* and_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(269);
        case 269:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(270);
        case 270:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(271);
        case 271:;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(272);
        case 272:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP+c->Y);
            ACCESS_END(273);
        case 273:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(274);
        case 274:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 275: /* rla_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(276);
        case 276:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(277);
        case 277:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(278);
        case 278:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(279);
        case 279:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(280);
        case 280:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(281);
        case 281:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(282);
        case 282:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(283);
        case 283:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 284: /* and_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(285);
        case 285:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(286);
        case 286:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(287);
        case 287:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(288);
        case 288:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 289: /* rol_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(290);
        case 290:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(291);
        case 291:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(292);
        case 292:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(293);
        case 293:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(294);
        case 294:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(295);
        case 295:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 296: /* rla_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(297);
        case 297:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(298);
        case 298:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(299);
        case 299:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(300);
        case 300:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(301);
        case 301:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(302);
        case 302:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 303: /* sec_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(304);
        case 304:;
            c->P |= F_C;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(305);
        case 305:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 306: /* and_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(307);
        case 307:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(308);
        case 308:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(309);
        case 309:;
            }
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(310);
        case 310:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(311);
        case 311:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 312: /* rla_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(313);
        case 313:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(314);
        case 314:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(315);
        case 315:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(316);
        case 316:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(317);
        case 317:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(318);
        case 318:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(319);
        case 319:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 320: /* and_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(321);
        case 321:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(322);
        case 322:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(323);
        case 323:;
            }
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(324);
        case 324:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(325);
        case 325:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 326: /* rol_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(327);
        case 327:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(328);
        case 328:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(329);
        case 329:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(330);
        case 330:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(331);
        case 331:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(332);
        case 332:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(333);
        case 333:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 334: /* rla_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(335);
        case 335:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(336);
        case 336:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(337);
        case 337:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(338);
        case 338:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(339);
        case 339:;
            c->TMP2 = do_rol(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(340);
        case 340:;
            c->A &= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(341);
        case 341:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 342: /* rti_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(343);
        case 343:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->SP);
            ACCESS_END(344);
        case 344:;
            c->SP=set_l(c->SP,c->SP+1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->P = read_bus(m,c->SP) | (F_B|F_E);
            ACCESS_END(345);
        case 345:;
            c->SP=set_l(c->SP,c->SP+1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->PC = read_bus(m,c->SP);
            ACCESS_END(346);
        case 346:;
            c->SP=set_l(c->SP,c->SP+1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->PC = set_h(c->PC, read_bus(m,c->SP));
            ACCESS_END(347);
        case 347:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(348);
        case 348:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 349: /* eor_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(350);
        case 350:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(351);
        case 351:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(352);
        case 352:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(353);
        case 353:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(354);
        case 354:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(355);
        case 355:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 356: /* sre_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(357);
        case 357:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(358);
        case 358:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(359);
        case 359:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(360);
        case 360:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(361);
        case 361:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(362);
        case 362:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(363);
        case 363:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(364);
        case 364:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 365: /* eor_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(366);
        case 366:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(367);
        case 367:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(368);
        case 368:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 369: /* lsr_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(370);
        case 370:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(371);
        case 371:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(372);
        case 372:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(373);
        case 373:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(374);
        case 374:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 375: /* sre_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(376);
        case 376:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(377);
        case 377:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(378);
        case 378:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(379);
        case 379:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(380);
        case 380:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 381: /* pha_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(382);
        case 382:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->SP, c->A);
            ACCESS_END(383);
        case 383:;
            c->SP=set_l(c->SP,c->SP-1);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(384);
        case 384:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 385: /* eor_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(386);
        case 386:;
            c->PC++;
            c->A ^= c->TMP;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(387);
        case 387:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 388: /* lsr_acc */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(389);
        case 389:;
            c->A = do_lsr(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(390);
        case 390:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 391: /* asr_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(392);
        case 392:;
            c->PC++;
            c->A = do_lsr(c, c->A & c->TMP);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(393);
        case 393:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 394: /* jmp_adr */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(395);
        case 395:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(396);
        case 396:;
            c->PC = c->TMP;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(397);
        case 397:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 398: /* eor_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(399);
        case 399:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(400);
        case 400:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(401);
        case 401:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(402);
        case 402:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 403: /* lsr_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(404);
        case 404:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(405);
        case 405:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(406);
        case 406:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(407);
        case 407:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(408);
        case 408:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(409);
        case 409:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 410: /* sre_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(411);
        case 411:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(412);
        case 412:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(413);
        case 413:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(414);
        case 414:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(415);
        case 415:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(416);
        case 416:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 417: /* bvc_rel */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(418);
        case 418:;
            c->PC++;
            if(!(c->P & F_V)) {
                if(page_changing(c->PC, (int8_t)(c->TMP))) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,c->PC);
            ACCESS_END(419);
        case 419:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,set_l(c->PC, c->PC+(int8_t)(c->TMP)));
            ACCESS_END(420);
        case 420:;
                } else {
            ACCESS_BEGIN();
                    read_bus(m,c->PC);
            ACCESS_END(421);
        case 421:;
                }
                c->PC += (int8_t)(c->TMP);
            }
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(422);
        case 422:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 423: /* eor_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(424);
        case 424:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(425);
        case 425:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(426);
        case 426:;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(427);
        case 427:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP+c->Y);
            ACCESS_END(428);
        case 428:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(429);
        case 429:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 430: /* sre_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(431);
        case 431:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(432);
        case 432:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(433);
        case 433:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(434);
        case 434:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(435);
        case 435:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(436);
        case 436:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(437);
        case 437:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(438);
        case 438:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 439: /* eor_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(440);
        case 440:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(441);
        case 441:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(442);
        case 442:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(443);
        case 443:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 444: /* lsr_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(445);
        case 445:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(446);
        case 446:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(447);
        case 447:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(448);
        case 448:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(449);
        case 449:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(450);
        case 450:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 451: /* sre_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(452);
        case 452:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(453);
        case 453:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(454);
        case 454:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(455);
        case 455:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(456);
        case 456:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(457);
        case 457:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 458: /* cli_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(459);
        case 459:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(460);
        case 460:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            c->P &= ~F_I; // Do *not* move it before the prefetch
            break;
        case 461: /* eor_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(462);
        case 462:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(463);
        case 463:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(464);
        case 464:;
            }
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(465);
        case 465:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(466);
        case 466:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 467: /* sre_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(468);
        case 468:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(469);
        case 469:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(470);
        case 470:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(471);
        case 471:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(472);
        case 472:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(473);
        case 473:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(474);
        case 474:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 475: /* eor_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(476);
        case 476:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(477);
        case 477:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(478);
        case 478:;
            }
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(479);
        case 479:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(480);
        case 480:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 481: /* lsr_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(482);
        case 482:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(483);
        case 483:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(484);
        case 484:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(485);
        case 485:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(486);
        case 486:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(487);
        case 487:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(488);
        case 488:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 489: /* sre_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(490);
        case 490:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(491);
        case 491:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(492);
        case 492:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(493);
        case 493:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(494);
        case 494:;
            c->TMP2 = do_lsr(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(495);
        case 495:;
            c->A ^= c->TMP2;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(496);
        case 496:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 497: /* rts_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(498);
        case 498:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->SP);
            ACCESS_END(499);
        case 499:;
            c->SP=set_l(c->SP,c->SP+1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->PC = read_bus(m,c->SP);
            ACCESS_END(500);
        case 500:;
            c->SP=set_l(c->SP,c->SP+1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->PC = set_h(c->PC, read_bus(m,c->SP));
            ACCESS_END(501);
        case 501:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(502);
        case 502:;
            c->PC++;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(503);
        case 503:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 504: /* adc_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(505);
        case 505:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(506);
        case 506:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(507);
        case 507:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(508);
        case 508:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(509);
        case 509:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(510);
        case 510:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 511: /* rra_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(512);
        case 512:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(513);
        case 513:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(514);
        case 514:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(515);
        case 515:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(516);
        case 516:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(517);
        case 517:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(518);
        case 518:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(519);
        case 519:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 520: /* adc_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(521);
        case 521:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(522);
        case 522:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(523);
        case 523:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 524: /* ror_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(525);
        case 525:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(526);
        case 526:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(527);
        case 527:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(528);
        case 528:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(529);
        case 529:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 530: /* rra_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(531);
        case 531:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(532);
        case 532:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(533);
        case 533:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(534);
        case 534:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(535);
        case 535:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 536: /* pla_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(537);
        case 537:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->SP);
            ACCESS_END(538);
        case 538:;
            c->SP=set_l(c->SP,c->SP+1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,c->SP);
            ACCESS_END(539);
        case 539:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(540);
        case 540:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 541: /* adc_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(542);
        case 542:;
            c->PC++;
            do_adc(c, c->TMP);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(543);
        case 543:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 544: /* ror_acc */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(545);
        case 545:;
            c->A = do_ror(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(546);
        case 546:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 547: /* arr_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(548);
        case 548:;
            c->PC++;
            c->A &= c->TMP;
            do_arr(c);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(549);
        case 549:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 550: /* jmp_ind */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(551);
        case 551:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(552);
        case 552:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->PC = read_bus(m,c->TMP);
            ACCESS_END(553);
        case 553:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->PC = set_h(c->PC, read_bus(m,set_l(c->TMP, c->TMP+1)));
            ACCESS_END(554);
        case 554:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(555);
        case 555:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 556: /* adc_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(557);
        case 557:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(558);
        case 558:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(559);
        case 559:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(560);
        case 560:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 561: /* ror_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(562);
        case 562:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(563);
        case 563:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(564);
        case 564:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(565);
        case 565:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(566);
        case 566:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(567);
        case 567:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 568: /* rra_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(569);
        case 569:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(570);
        case 570:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(571);
        case 571:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(572);
        case 572:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(573);
        case 573:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(574);
        case 574:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 575: /* bvs_rel */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(576);
        case 576:;
            c->PC++;
            if(c->P & F_V) {
                if(page_changing(c->PC, (int8_t)(c->TMP))) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,c->PC);
            ACCESS_END(577);
        case 577:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,set_l(c->PC, c->PC+(int8_t)(c->TMP)));
            ACCESS_END(578);
        case 578:;
                } else {
            ACCESS_BEGIN();
                    read_bus(m,c->PC);
            ACCESS_END(579);
        case 579:;
                }
                c->PC += (int8_t)(c->TMP);
            }
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(580);
        case 580:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 581: /* adc_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(582);
        case 582:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(583);
        case 583:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(584);
        case 584:;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(585);
        case 585:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP+c->Y);
            ACCESS_END(586);
        case 586:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(587);
        case 587:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 588: /* rra_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(589);
        case 589:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(590);
        case 590:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(591);
        case 591:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(592);
        case 592:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(593);
        case 593:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(594);
        case 594:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(595);
        case 595:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(596);
        case 596:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 597: /* adc_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(598);
        case 598:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(599);
        case 599:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(600);
        case 600:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(601);
        case 601:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 602: /* ror_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(603);
        case 603:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(604);
        case 604:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(605);
        case 605:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(606);
        case 606:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(607);
        case 607:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(608);
        case 608:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 609: /* rra_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(610);
        case 610:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(611);
        case 611:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(612);
        case 612:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(613);
        case 613:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(614);
        case 614:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(615);
        case 615:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 616: /* sei_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(617);
        case 617:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(618);
        case 618:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            c->P |= F_I; // Do *not* move it before the prefetch
            break;
        case 619: /* adc_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(620);
        case 620:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(621);
        case 621:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(622);
        case 622:;
            }
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(623);
        case 623:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(624);
        case 624:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 625: /* rra_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(626);
        case 626:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(627);
        case 627:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(628);
        case 628:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(629);
        case 629:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(630);
        case 630:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(631);
        case 631:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(632);
        case 632:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 633: /* adc_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(634);
        case 634:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(635);
        case 635:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(636);
        case 636:;
            }
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(637);
        case 637:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(638);
        case 638:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 639: /* ror_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(640);
        case 640:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(641);
        case 641:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(642);
        case 642:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(643);
        case 643:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(644);
        case 644:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(645);
        case 645:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(646);
        case 646:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 647: /* rra_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(648);
        case 648:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(649);
        case 649:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(650);
        case 650:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(651);
        case 651:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(652);
        case 652:;
            c->TMP2 = do_ror(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(653);
        case 653:;
            do_adc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(654);
        case 654:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 655: /* nop_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(656);
        case 656:;
            c->PC++;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(657);
        case 657:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 658: /* sta_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(659);
        case 659:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(660);
        case 660:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(661);
        case 661:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(662);
        case 662:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->A);
            ACCESS_END(663);
        case 663:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(664);
        case 664:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 665: /* sax_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(666);
        case 666:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(667);
        case 667:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(668);
        case 668:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(669);
        case 669:;
            c->TMP2 = c->A & c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(670);
        case 670:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(671);
        case 671:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 672: /* sty_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(673);
        case 673:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->Y);
            ACCESS_END(674);
        case 674:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(675);
        case 675:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 676: /* sta_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(677);
        case 677:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->A);
            ACCESS_END(678);
        case 678:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(679);
        case 679:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 680: /* stx_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(681);
        case 681:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->X);
            ACCESS_END(682);
        case 682:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(683);
        case 683:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 684: /* sax_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(685);
        case 685:;
            c->PC++;
            c->TMP2 = c->A & c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(686);
        case 686:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(687);
        case 687:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 688: /* dey_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(689);
        case 689:;
            c->Y--;
            set_nz(c, c->Y);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(690);
        case 690:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 691: /* txa_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(692);
        case 692:;
            c->A = c->X;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(693);
        case 693:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 694: /* ane_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(695);
        case 695:;
            c->PC++;
            c->A &= c->TMP & c->X;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(696);
        case 696:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 697: /* sty_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(698);
        case 698:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(699);
        case 699:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->Y);
            ACCESS_END(700);
        case 700:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(701);
        case 701:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 702: /* sta_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(703);
        case 703:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(704);
        case 704:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->A);
            ACCESS_END(705);
        case 705:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(706);
        case 706:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 707: /* stx_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(708);
        case 708:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(709);
        case 709:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->X);
            ACCESS_END(710);
        case 710:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(711);
        case 711:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 712: /* sax_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(713);
        case 713:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(714);
        case 714:;
            c->PC++;
            c->TMP2 = c->A & c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(715);
        case 715:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(716);
        case 716:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 717: /* bcc_rel */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(718);
        case 718:;
            c->PC++;
            if(!(c->P & F_C)) {
                if(page_changing(c->PC, (int8_t)(c->TMP))) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,c->PC);
            ACCESS_END(719);
        case 719:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,set_l(c->PC, c->PC+(int8_t)(c->TMP)));
            ACCESS_END(720);
        case 720:;
                } else {
            ACCESS_BEGIN();
                    read_bus(m,c->PC);
            ACCESS_END(721);
        case 721:;
                }
                c->PC += (int8_t)(c->TMP);
            }
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(722);
        case 722:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 723: /* sta_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(724);
        case 724:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(725);
        case 725:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(726);
        case 726:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(727);
        case 727:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP+c->Y, c->A);
            ACCESS_END(728);
        case 728:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(729);
        case 729:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 730: /* sha_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(731);
        case 731:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(732);
        case 732:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(733);
        case 733:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(734);
        case 734:;
            c->TMP2 = c->A & c->X & ((c->TMP >> 8)+1);
            if(page_changing(c->TMP, c->Y))
                c->TMP = set_h(c->TMP+c->Y, c->TMP2);
            else
                c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(735);
        case 735:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(736);
        case 736:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 737: /* sty_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(738);
        case 738:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(739);
        case 739:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,(uint8_t)(c->TMP+c->X), c->Y);
            ACCESS_END(740);
        case 740:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(741);
        case 741:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 742: /* sta_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(743);
        case 743:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(744);
        case 744:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,(uint8_t)(c->TMP+c->X), c->A);
            ACCESS_END(745);
        case 745:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(746);
        case 746:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 747: /* stx_zpy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(748);
        case 748:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(749);
        case 749:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,(uint8_t)(c->TMP+c->Y), c->X);
            ACCESS_END(750);
        case 750:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(751);
        case 751:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 752: /* sax_zpy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(753);
        case 753:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(754);
        case 754:;
            c->TMP = (uint8_t)(c->TMP+c->Y);
            c->TMP2 = c->A & c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(755);
        case 755:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(756);
        case 756:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 757: /* tya_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(758);
        case 758:;
            c->A = c->Y;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(759);
        case 759:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 760: /* sta_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(761);
        case 761:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(762);
        case 762:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(763);
        case 763:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP+c->Y, c->A);
            ACCESS_END(764);
        case 764:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(765);
        case 765:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 766: /* txs_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(767);
        case 767:;
            c->SP = set_l(c->SP, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(768);
        case 768:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 769: /* shs_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(770);
        case 770:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(771);
        case 771:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(772);
        case 772:;
            c->SP = set_l(c->SP, c->A & c->X);
            c->TMP2 = c->A & c->X & ((c->TMP >> 8)+1);
            if(page_changing(c->TMP, c->Y))
                c->TMP = set_h(c->TMP+c->Y, c->TMP2);
            else
                c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(773);
        case 773:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(774);
        case 774:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 775: /* shy_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(776);
        case 776:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(777);
        case 777:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(778);
        case 778:;
            c->TMP2 = c->Y & ((c->TMP >> 8)+1);
            if(page_changing(c->TMP, c->X))
                c->TMP = set_h(c->TMP+c->X, c->TMP2);
            else
                c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(779);
        case 779:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(780);
        case 780:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 781: /* sta_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(782);
        case 782:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(783);
        case 783:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(784);
        case 784:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP+c->X, c->A);
            ACCESS_END(785);
        case 785:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(786);
        case 786:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 787: /* shx_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(788);
        case 788:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(789);
        case 789:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(790);
        case 790:;
            c->TMP2 = c->X & ((c->TMP >> 8)+1);
            if(page_changing(c->TMP, c->Y))
                c->TMP = set_h(c->TMP+c->Y, c->TMP2);
            else
                c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(791);
        case 791:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(792);
        case 792:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 793: /* sha_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(794);
        case 794:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(795);
        case 795:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(796);
        case 796:;
            c->TMP2 = c->A & c->X & ((c->TMP >> 8)+1);
            if(page_changing(c->TMP, c->Y))
                c->TMP = set_h(c->TMP+c->Y, c->TMP2);
            else
                c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(797);
        case 797:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(798);
        case 798:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 799: /* ldy_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->Y = read_bus(m,c->PC);
            ACCESS_END(800);
        case 800:;
            c->PC++;
            set_nz(c, c->Y);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(801);
        case 801:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 802: /* lda_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(803);
        case 803:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(804);
        case 804:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(805);
        case 805:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(806);
        case 806:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,c->TMP);
            ACCESS_END(807);
        case 807:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(808);
        case 808:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 809: /* ldx_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->X = read_bus(m,c->PC);
            ACCESS_END(810);
        case 810:;
            c->PC++;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(811);
        case 811:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 812: /* lax_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(813);
        case 813:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(814);
        case 814:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(815);
        case 815:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(816);
        case 816:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = c->X = read_bus(m,c->TMP);
            ACCESS_END(817);
        case 817:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(818);
        case 818:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 819: /* ldy_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(820);
        case 820:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->Y = read_bus(m,c->TMP);
            ACCESS_END(821);
        case 821:;
            set_nz(c, c->Y);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(822);
        case 822:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 823: /* lda_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(824);
        case 824:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,c->TMP);
            ACCESS_END(825);
        case 825:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(826);
        case 826:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 827: /* ldx_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(828);
        case 828:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->X = read_bus(m,c->TMP);
            ACCESS_END(829);
        case 829:;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(830);
        case 830:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 831: /* lax_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(832);
        case 832:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = c->X = read_bus(m,c->TMP);
            ACCESS_END(833);
        case 833:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(834);
        case 834:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 835: /* tay_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(836);
        case 836:;
            c->Y = c->A;
            set_nz(c, c->Y);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(837);
        case 837:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 838: /* lda_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,c->PC);
            ACCESS_END(839);
        case 839:;
            c->PC++;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(840);
        case 840:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 841: /* tax_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(842);
        case 842:;
            c->X = c->A;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(843);
        case 843:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 844: /* lxa_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = c->X = read_bus(m,c->PC);
            ACCESS_END(845);
        case 845:;
            c->PC++;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(846);
        case 846:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 847: /* ldy_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(848);
        case 848:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(849);
        case 849:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->Y = read_bus(m,c->TMP);
            ACCESS_END(850);
        case 850:;
            set_nz(c, c->Y);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(851);
        case 851:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 852: /* lda_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(853);
        case 853:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(854);
        case 854:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,c->TMP);
            ACCESS_END(855);
        case 855:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(856);
        case 856:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 857: /* ldx_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(858);
        case 858:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(859);
        case 859:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->X = read_bus(m,c->TMP);
            ACCESS_END(860);
        case 860:;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(861);
        case 861:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 862: /* lax_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(863);
        case 863:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(864);
        case 864:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = c->X = read_bus(m,c->TMP);
            ACCESS_END(865);
        case 865:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(866);
        case 866:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 867: /* bcs_rel */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(868);
        case 868:;
            c->PC++;
            if(c->P & F_C) {
                if(page_changing(c->PC, (int8_t)(c->TMP))) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,c->PC);
            ACCESS_END(869);
        case 869:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,set_l(c->PC, c->PC+(int8_t)(c->TMP)));
            ACCESS_END(870);
        case 870:;
                } else {
            ACCESS_BEGIN();
                    read_bus(m,c->PC);
            ACCESS_END(871);
        case 871:;
                }
                c->PC += (int8_t)(c->TMP);
            }
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(872);
        case 872:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 873: /* lda_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(874);
        case 874:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(875);
        case 875:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(876);
        case 876:;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(877);
        case 877:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,c->TMP+c->Y);
            ACCESS_END(878);
        case 878:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(879);
        case 879:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 880: /* lax_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(881);
        case 881:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(882);
        case 882:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(883);
        case 883:;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(884);
        case 884:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = c->X = read_bus(m,c->TMP+c->Y);
            ACCESS_END(885);
        case 885:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(886);
        case 886:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 887: /* ldy_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(888);
        case 888:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(889);
        case 889:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->Y = read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(890);
        case 890:;
            set_nz(c, c->Y);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(891);
        case 891:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 892: /* lda_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(893);
        case 893:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(894);
        case 894:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(895);
        case 895:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(896);
        case 896:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 897: /* ldx_zpy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(898);
        case 898:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(899);
        case 899:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->X = read_bus(m,(uint8_t)(c->TMP+c->Y));
            ACCESS_END(900);
        case 900:;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(901);
        case 901:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 902: /* lax_zpy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(903);
        case 903:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(904);
        case 904:;
            c->TMP = (uint8_t)(c->TMP+c->Y);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = c->X = read_bus(m,c->TMP);
            ACCESS_END(905);
        case 905:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(906);
        case 906:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 907: /* clv_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(908);
        case 908:;
            c->P &= ~F_V;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(909);
        case 909:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 910: /* lda_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(911);
        case 911:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(912);
        case 912:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(913);
        case 913:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,c->TMP + c->Y);
            ACCESS_END(914);
        case 914:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(915);
        case 915:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 916: /* tsx_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(917);
        case 917:;
            c->X = c->SP;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(918);
        case 918:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 919: /* las_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(920);
        case 920:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(921);
        case 921:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(922);
        case 922:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP+c->Y);
            ACCESS_END(923);
        case 923:;
            c->A = c->TMP2 | 0x51;
            c->X = 0xff;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(924);
        case 924:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 925: /* ldy_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(926);
        case 926:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(927);
        case 927:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(928);
        case 928:;
            }
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->Y = read_bus(m,c->TMP);
            ACCESS_END(929);
        case 929:;
            set_nz(c, c->Y);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(930);
        case 930:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 931: /* lda_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(932);
        case 932:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(933);
        case 933:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(934);
        case 934:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = read_bus(m,c->TMP + c->X);
            ACCESS_END(935);
        case 935:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(936);
        case 936:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 937: /* ldx_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(938);
        case 938:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(939);
        case 939:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(940);
        case 940:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->X = read_bus(m,c->TMP + c->Y);
            ACCESS_END(941);
        case 941:;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(942);
        case 942:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 943: /* lax_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(944);
        case 944:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(945);
        case 945:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(946);
        case 946:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->A = c->X = read_bus(m,c->TMP+c->Y);
            ACCESS_END(947);
        case 947:;
            set_nz(c, c->A);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(948);
        case 948:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 949: /* cpy_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(950);
        case 950:;
            c->PC++;
            do_cmp(c, c->Y, c->TMP);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(951);
        case 951:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 952: /* cmp_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(953);
        case 953:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(954);
        case 954:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(955);
        case 955:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(956);
        case 956:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(957);
        case 957:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(958);
        case 958:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 959: /* dcp_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(960);
        case 960:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(961);
        case 961:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(962);
        case 962:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(963);
        case 963:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(964);
        case 964:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(965);
        case 965:;
            c->TMP2--;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(966);
        case 966:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(967);
        case 967:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 968: /* cpy_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(969);
        case 969:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(970);
        case 970:;
            do_cmp(c, c->Y, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(971);
        case 971:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 972: /* cmp_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(973);
        case 973:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(974);
        case 974:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(975);
        case 975:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 976: /* dec_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(977);
        case 977:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(978);
        case 978:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(979);
        case 979:;
            c->TMP2--;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(980);
        case 980:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(981);
        case 981:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 982: /* dcp_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(983);
        case 983:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(984);
        case 984:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(985);
        case 985:;
            c->TMP2--;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(986);
        case 986:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(987);
        case 987:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 988: /* iny_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(989);
        case 989:;
            c->Y++;
            set_nz(c, c->Y);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(990);
        case 990:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 991: /* cmp_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(992);
        case 992:;
            c->PC++;
            do_cmp(c, c->A, c->TMP);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(993);
        case 993:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 994: /* dex_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(995);
        case 995:;
            c->X--;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(996);
        case 996:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 997: /* sbx_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(998);
        case 998:;
            c->PC++;
            c->X &= c->A;
            if(c->X < c->TMP2)
                c->P &= ~F_C;
            else
                c->P |= F_C;
            c->X -= c->TMP2;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(999);
        case 999:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1000: /* cpy_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1001);
        case 1001:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1002);
        case 1002:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1003);
        case 1003:;
            do_cmp(c, c->Y, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1004);
        case 1004:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1005: /* cmp_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1006);
        case 1006:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1007);
        case 1007:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1008);
        case 1008:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1009);
        case 1009:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1010: /* dec_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1011);
        case 1011:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1012);
        case 1012:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1013);
        case 1013:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1014);
        case 1014:;
            c->TMP2--;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1015);
        case 1015:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1016);
        case 1016:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1017: /* dcp_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1018);
        case 1018:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1019);
        case 1019:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1020);
        case 1020:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1021);
        case 1021:;
            c->TMP2--;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1022);
        case 1022:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1023);
        case 1023:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1024: /* bne_rel */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1025);
        case 1025:;
            c->PC++;
            if(!(c->P & F_Z)) {
                if(page_changing(c->PC, (int8_t)(c->TMP))) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,c->PC);
            ACCESS_END(1026);
        case 1026:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,set_l(c->PC, c->PC+(int8_t)(c->TMP)));
            ACCESS_END(1027);
        case 1027:;
                } else {
            ACCESS_BEGIN();
                    read_bus(m,c->PC);
            ACCESS_END(1028);
        case 1028:;
                }
                c->PC += (int8_t)(c->TMP);
            }
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1029);
        case 1029:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1030: /* cmp_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(1031);
        case 1031:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(1032);
        case 1032:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(1033);
        case 1033:;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(1034);
        case 1034:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP+c->Y);
            ACCESS_END(1035);
        case 1035:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1036);
        case 1036:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1037: /* dcp_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(1038);
        case 1038:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(1039);
        case 1039:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(1040);
        case 1040:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(1041);
        case 1041:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1042);
        case 1042:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1043);
        case 1043:;
            c->TMP2--;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1044);
        case 1044:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1045);
        case 1045:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1046: /* cmp_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1047);
        case 1047:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(1048);
        case 1048:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(1049);
        case 1049:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1050);
        case 1050:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1051: /* dec_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1052);
        case 1052:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(1053);
        case 1053:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1054);
        case 1054:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1055);
        case 1055:;
            c->TMP2--;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1056);
        case 1056:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1057);
        case 1057:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1058: /* dcp_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1059);
        case 1059:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(1060);
        case 1060:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1061);
        case 1061:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1062);
        case 1062:;
            c->TMP2--;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1063);
        case 1063:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1064);
        case 1064:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1065: /* cld_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(1066);
        case 1066:;
            c->P &= ~F_D;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1067);
        case 1067:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1068: /* cmp_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1069);
        case 1069:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1070);
        case 1070:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(1071);
        case 1071:;
            }
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1072);
        case 1072:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1073);
        case 1073:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1074: /* dcp_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1075);
        case 1075:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1076);
        case 1076:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(1077);
        case 1077:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1078);
        case 1078:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1079);
        case 1079:;
            c->TMP2--;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1080);
        case 1080:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1081);
        case 1081:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1082: /* cmp_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1083);
        case 1083:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1084);
        case 1084:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(1085);
        case 1085:;
            }
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1086);
        case 1086:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1087);
        case 1087:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1088: /* dec_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1089);
        case 1089:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1090);
        case 1090:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(1091);
        case 1091:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1092);
        case 1092:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1093);
        case 1093:;
            c->TMP2--;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1094);
        case 1094:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1095);
        case 1095:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1096: /* dcp_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1097);
        case 1097:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1098);
        case 1098:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(1099);
        case 1099:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1100);
        case 1100:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1101);
        case 1101:;
            c->TMP2--;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1102);
        case 1102:;
            do_cmp(c, c->A, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1103);
        case 1103:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1104: /* cpx_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1105);
        case 1105:;
            c->PC++;
            do_cmp(c, c->X, c->TMP);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1106);
        case 1106:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1107: /* sbc_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(1108);
        case 1108:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(1109);
        case 1109:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(1110);
        case 1110:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(1111);
        case 1111:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1112);
        case 1112:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1113);
        case 1113:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1114: /* isb_idx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(1115);
        case 1115:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP2);
            ACCESS_END(1116);
        case 1116:;
            c->TMP2 += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2 & 0xff);
            ACCESS_END(1117);
        case 1117:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(1118);
        case 1118:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1119);
        case 1119:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1120);
        case 1120:;
            c->TMP2++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1121);
        case 1121:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1122);
        case 1122:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1123: /* cpx_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1124);
        case 1124:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1125);
        case 1125:;
            do_cmp(c, c->X, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1126);
        case 1126:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1127: /* sbc_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1128);
        case 1128:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1129);
        case 1129:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1130);
        case 1130:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1131: /* inc_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1132);
        case 1132:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1133);
        case 1133:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1134);
        case 1134:;
            c->TMP2++;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1135);
        case 1135:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1136);
        case 1136:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1137: /* isb_zpg */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1138);
        case 1138:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1139);
        case 1139:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1140);
        case 1140:;
            c->TMP2++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1141);
        case 1141:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1142);
        case 1142:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1143: /* inx_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(1144);
        case 1144:;
            c->X++;
            set_nz(c, c->X);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1145);
        case 1145:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1146: /* sbc_imm */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1147);
        case 1147:;
            c->PC++;
            do_sbc(c, c->TMP);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1148);
        case 1148:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1149: /* cpx_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1150);
        case 1150:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1151);
        case 1151:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1152);
        case 1152:;
            do_cmp(c, c->X, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1153);
        case 1153:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1154: /* sbc_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1155);
        case 1155:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1156);
        case 1156:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1157);
        case 1157:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1158);
        case 1158:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1159: /* inc_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1160);
        case 1160:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1161);
        case 1161:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1162);
        case 1162:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1163);
        case 1163:;
            c->TMP2++;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1164);
        case 1164:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1165);
        case 1165:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1166: /* isb_aba */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1167);
        case 1167:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1168);
        case 1168:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1169);
        case 1169:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1170);
        case 1170:;
            c->TMP2++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1171);
        case 1171:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1172);
        case 1172:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1173: /* beq_rel */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1174);
        case 1174:;
            c->PC++;
            if(c->P & F_Z) {
                if(page_changing(c->PC, (int8_t)(c->TMP))) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,c->PC);
            ACCESS_END(1175);
        case 1175:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                    read_bus(m,set_l(c->PC, c->PC+(int8_t)(c->TMP)));
            ACCESS_END(1176);
        case 1176:;
                } else {
            ACCESS_BEGIN();
                    read_bus(m,c->PC);
            ACCESS_END(1177);
        case 1177:;
                }
                c->PC += (int8_t)(c->TMP);
            }
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1178);
        case 1178:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1179: /* sbc_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(1180);
        case 1180:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(1181);
        case 1181:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(1182);
        case 1182:;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(1183);
        case 1183:;
            }
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP+c->Y);
            ACCESS_END(1184);
        case 1184:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1185);
        case 1185:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1186: /* isb_idy */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->PC);
            ACCESS_END(1187);
        case 1187:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->TMP2);
            ACCESS_END(1188);
        case 1188:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,(c->TMP2+1) & 0xff));
            ACCESS_END(1189);
        case 1189:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(1190);
        case 1190:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1191);
        case 1191:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1192);
        case 1192:;
            c->TMP2++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1193);
        case 1193:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1194);
        case 1194:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1195: /* sbc_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1196);
        case 1196:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(1197);
        case 1197:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,(uint8_t)(c->TMP+c->X));
            ACCESS_END(1198);
        case 1198:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1199);
        case 1199:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1200: /* inc_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1201);
        case 1201:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(1202);
        case 1202:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1203);
        case 1203:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1204);
        case 1204:;
            c->TMP2++;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1205);
        case 1205:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1206);
        case 1206:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1207: /* isb_zpx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1208);
        case 1208:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->TMP);
            ACCESS_END(1209);
        case 1209:;
            c->TMP = (uint8_t)(c->TMP+c->X);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1210);
        case 1210:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1211);
        case 1211:;
            c->TMP2++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1212);
        case 1212:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1213);
        case 1213:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1214: /* sed_imp */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(1215);
        case 1215:;
            c->P |= F_D;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1216);
        case 1216:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1217: /* sbc_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1218);
        case 1218:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1219);
        case 1219:;
            c->PC++;
            if(page_changing(c->TMP, c->Y)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(1220);
        case 1220:;
            }
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1221);
        case 1221:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1222);
        case 1222:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1223: /* isb_aby */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1224);
        case 1224:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1225);
        case 1225:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->Y));
            ACCESS_END(1226);
        case 1226:;
            c->TMP += c->Y;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1227);
        case 1227:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1228);
        case 1228:;
            c->TMP2++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1229);
        case 1229:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1230);
        case 1230:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1231: /* sbc_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1232);
        case 1232:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1233);
        case 1233:;
            c->PC++;
            if(page_changing(c->TMP, c->X)) {
            ACCESS_BEGIN();
            c->irq_sampled=irq;
                read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(1234);
        case 1234:;
            }
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1235);
        case 1235:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1236);
        case 1236:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1237: /* inc_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1238);
        case 1238:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1239);
        case 1239:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(1240);
        case 1240:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1241);
        case 1241:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1242);
        case 1242:;
            c->TMP2++;
            set_nz(c, c->TMP2);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1243);
        case 1243:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1244);
        case 1244:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1245: /* isb_abx */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = read_bus(m,c->PC);
            ACCESS_END(1246);
        case 1246:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP = set_h(c->TMP, read_bus(m,c->PC));
            ACCESS_END(1247);
        case 1247:;
            c->PC++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,set_l(c->TMP, c->TMP+c->X));
            ACCESS_END(1248);
        case 1248:;
            c->TMP += c->X;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->TMP2 = read_bus(m,c->TMP);
            ACCESS_END(1249);
        case 1249:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1250);
        case 1250:;
            c->TMP2++;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            write_bus(m,c->TMP, c->TMP2);
            ACCESS_END(1251);
        case 1251:;
            do_sbc(c, c->TMP2);
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1252);
        case 1252:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        case 1253: /* reset */
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(1254);
        case 1254:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->PC);
            ACCESS_END(1255);
        case 1255:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->SP);
            ACCESS_END(1256);
        case 1256:;
            c->SP=set_l(c->SP,c->SP-1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->SP);
            ACCESS_END(1257);
        case 1257:;
            c->SP=set_l(c->SP,c->SP-1);
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            read_bus(m,c->SP);
            ACCESS_END(1258);
        case 1258:;
            c->SP=set_l(c->SP,c->SP-1);
            c->P |= F_I;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->PC = read_bus(m,0xfffc);
            ACCESS_END(1259);
        case 1259:;
            ACCESS_BEGIN();
            c->irq_sampled=irq;
            c->PC = set_h(c->PC, read_bus(m,0xfffd));
            ACCESS_END(1260);
        case 1260:;
            ACCESS_BEGIN();
            TRACE_PREFETCH();
            c->IR=read_bus(m,c->PC);
            ACCESS_END(1261);
        case 1261:
            if (c->nmi_pending || (c->irq_sampled && !(c->P & F_I))) {
                c->irq_taken=true; c->IR=0;
            } else ++c->PC;
            break;
        }
        micro=decode[c->IR];
        TRACE_MICRO(micro);
    }
}
