#ifndef __PARSER_H__
#define __PARSER_H__
/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] $YOUR_NAME$
 * [TERM] FALL $YEAR$
 * 
 ****************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include "error.h"
#include "hack.h"

#define MAX_HACK_ADDRESS INT16_MAX
#define MAX_INSTRUCTIONS MAX_HACK_ADDRESS
#define MAX_LINE_LENGTH  200
#define MAX_LABEL_LENGTH MAX_LINE_LENGTH-2
/** function prototypes **/
char *strip(char *s);
typedef int16_t hack_addr;
typedef int16_t opcode;


bool is_Atype(const char *);
bool is_label(const char *);
bool is_Ctype(const char *);
//typedef int16_t hack_addrl;
//typedef int16_t opcode;
char *extract_label(const char *line,char* label);
enum instr_type{
  invalid=-1,
  aType,
  cType,
};


typedef struct c_instruction{
  opcode a:1;
  opcode comp:7;
  opcode dest:4;
  opcode jump:4;
}c_instruction;
typedef struct a_instruction{
   union {
    hack_addr address;
    char *label;
  } operand;
  bool is_addr;
}a_instruction;

typedef struct instruction{
 union {
    a_instruction a;
    c_instruction c;
  } instr;
  enum instr_type itype;
}instruction;


int parse(FILE * file,instruction *instructions);
void parse_C_instruction(char *line, c_instruction *instr);
void add_predefined_symbols();
void assemble(const char * file_name, instruction* instructions, int num_instructions);
opcode instruction_to_opcode(c_instruction instr);
#define OPCODE_TO_BINARY(opcode)((opcode)& 0x8000 ? '1':'0'), ((opcode) & 0x4000 ? '1' : '0'), ((opcode) & 0x2000 ? '1' : '0'), ((opcode) & 0x1000 ? '1' : '0'), ((opcode) & 0x0800 ? '1' : '0'), ((opcode) & 0x0400 ? '1' : '0'), ((opcode) & 0x0200 ? '1' : '0'), ((opcode) & 0x0100 ? '1' : '0'), ((opcode) & 0x0080 ? '1' : '0'), ((opcode) & 0x0040 ? '1' : '0'), ((opcode) & 0x0020 ? '1' : '0'), ((opcode) & 0x0010 ? '1' : '0'), ((opcode) & 0x0008 ? '1' : '0'), ((opcode) & 0x0004 ? '1' : '0'), ((opcode) & 0x0002 ? '1' : '0'), ((opcode) & 0x0001 ? '1' : '0')
bool parse_A_instruction( const char *line, a_instruction *instr);
#endif 
