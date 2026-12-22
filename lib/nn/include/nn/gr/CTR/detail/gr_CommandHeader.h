#pragma once

// The header word of a PICA command (3dbrew "GPU/Internal Registers"): bits 0-15 register id, 16-19 byte mask,
// 20-27 number of extra parameters, 31 the extra parameters go to the following registers. Names are ours; macros,
// because the tables of commands are constant initializers.

#define PICA_COMMAND_HEADER_MASK(reg, mask) ((reg) | ((mask) << 16))
#define PICA_COMMAND_HEADER(reg) PICA_COMMAND_HEADER_MASK(reg, 0xF)
// extraCount more parameters for the same register
#define PICA_COMMAND_HEADER_BURST(reg, mask, extraCount) (PICA_COMMAND_HEADER_MASK(reg, mask) | ((extraCount) << 20))
// extraCount more parameters for the registers after reg
#define PICA_COMMAND_HEADER_SEQUENCE(reg, mask, extraCount) (PICA_COMMAND_HEADER_BURST(reg, mask, extraCount) | 0x80000000)
