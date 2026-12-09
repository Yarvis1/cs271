/****************************************
 * C-ploration 4 for CS 271
 * 
 * [NAME] $YOUR_NAME$
 * [TERM] FALL $YEAR$
 * 
 ****************************************/
#include "parser.h"
#include "symtable.h"

/* Function: strip
 * -------------
 * remove whitespace and comments from a line
 *
 * s: the char* string to strip
 *
 * returns: the stripped char* string
 */

void add_predefined_symbols(void){
  for (int i = 0; i < NUM_PREDEFINED_SYMBOLS; i++) {
    predefined_symbol sym = predefined_symbols[i];
    symtable_insert(sym.name, sym.address);
  }
}

  

char *strip(char *s){	
  char snew[strlen(s)+1];
  int i=0;
  for(char *s2=s; *s2;s2++){
    if(*s2=='/'&& *(s2+1)=='/'){
      break;
    }
    else if(!isspace((unsigned char)*s2)){
      snew[i++]=*s2;	
    }
  }
  snew[i]='\0';
  strcpy(s,snew);
  return s;
}

/* Function: parse
 * -------------
 * iterate each line in the file and strip whitespace and comments. 
 *
 * file: pointer to FILE to parse
 *
 * returns: nothing
 */
int parse(FILE * file,instruction *instructions){
  instruction instr;
  char line[MAX_LINE_LENGTH] = {0};
  unsigned int line_num = 0;
  unsigned int instr_num = 0;

  add_predefined_symbols();
  
  while (fgets(line, sizeof(line), file)) {
    line_num++;

    if (instr_num > MAX_INSTRUCTIONS) {
      exit_program(EXIT_TOO_MANY_INSTRUCTIONS, MAX_INSTRUCTIONS + 1);
    }

    strip(line);
    if (!*line) {
      continue;
    }

    char label[MAX_LABEL_LENGTH] = {0};
    char inst_type = ' ';
    char tmp_line[MAX_LINE_LENGTH];
    strcpy(tmp_line,line);
    
    
    if (is_Atype(line)) {
      inst_type = 'A';
      if (!parse_A_instruction(line, &instr.instr.a)){
	exit_program(EXIT_INVALID_A_INSTR, line_num,line);
      }
      instr.itype= aType;
    }
    else if (is_label(line)) {
      extract_label(line, label);
      if (isalpha(label[0]) == 0) {
        exit_program(EXIT_INVALID_LABEL, line_num, label);
      }
      if (symtable_find(label) != NULL) {
        exit_program(EXIT_SYMBOL_ALREADY_EXISTS, line_num, label);
      }
      symtable_insert(label, instr_num);
      continue;
    }
    else if (is_Ctype(line)) {
      parse_C_instruction(tmp_line,&instr.instr.c);
      if (instr.instr.c.dest == DEST_INVALID) {
        exit_program(EXIT_INVALID_C_DEST, line_num, line);
      }
      if (instr.instr.c.comp == COMP_INVALID) {
        exit_program(EXIT_INVALID_C_COMP, line_num, line);
      }
      if (instr.instr.c.jump == JMP_INVALID) {
        exit_program(EXIT_INVALID_C_JUMP, line_num, line);
      }
      instr.itype = cType;
      inst_type = 'C';
    }
    
    if (instr.itype == aType) {
      if (instr.instr.a.is_addr) {
        printf("A: %d\n", instr.instr.a.operand.address);
      } else {
        printf("A: %s\n", instr.instr.a.operand.label);
      }
    }
    else if (instr.itype == cType) {
      printf("C: d=%d, c=%d, j=%d\n", instr.instr.c.dest,
             instr.instr.c.comp, instr.instr.c.jump);
    }
    
    instructions[instr_num++] = instr;
  }
  return instr_num;
}  

void parse_C_instruction(char *line, c_instruction *instr){
  char *temp =strtok(line, ";");
  char *jump = strtok(NULL,";");
  char *dest = strtok(temp, "=");
  char *comp = strtok(NULL, "=");

  if (comp == NULL){
    comp=dest;
    dest=NULL;
  }
  int a;
  instr->jump = str_to_jumpid(jump);
  instr->comp = str_to_compid(comp, &a);
  instr->a = (a == 0) ? 0 : 1;
  instr->dest = str_to_destid(dest);
}



bool parse_A_instruction(const char *line, a_instruction *instr){
  char *s = (char*)malloc(strlen(line));
  strcpy(s, line + 1);
  char *s_end = NULL;
  long result = strtol(s, &s_end, 10);

  if (s == s_end) {
    /* no digits at all: a label */
    instr->operand.label = (char*)malloc(strlen(line));
    strcpy(instr->operand.label, s);
    instr->is_addr = false;
  }
  else if (*s_end != 0) {
    /* mix of digits and other characters: invalid */
    free(s);
    return false;
  }
  else {
    /* all digits: an address */
    instr->operand.address = (hack_addr)result;
    instr->is_addr = true;
  }
  free(s);
  return true;
}


bool is_Atype(const char *line){
  if ((int)line[0]==64){
    return true;
  }
  else{
    return false;
  }
}
bool is_label(const char *line){
  if((int)line[strlen(line)-1]==41&& (int)line[0]==40){
    return true;
  }
  else{
    return false;
  }
}

bool is_Ctype(const char *line){
  if(is_Atype(line)==false&&is_label(line)==false){
    return true;
  }
  else{
    return false;
  }
  
}
char *extract_label(const char *line,char* label){
  int j=0;
  for(int i=0;i<strlen(line);i++){
    if ((int)line[i]!=40&&(int)line[i]!=41){
      label[j]=line[i];
      j++;
    }
    label[j]='\0';
  }
  return label;
}
opcode instruction_to_opcode(c_instruction instr){
opcode op =0;
op |=(7<<13);
op|=((instr.a & 0x1)<<12);
op|= ((instr.comp&0x3F)<<6);
op|=((instr.dest & 0x7)<<3);
op|=(instr.jump&0x7);
return op;
}
void assemble(const char * file_name, instruction* instructions, int num_instructions){
char * out_name= malloc(strlen(file_name)+strlen(".hack")+1);
strcpy(out_name,file_name);
strcat(out_name,".hack");
FILE *fout=fopen(out_name,"w");
free(out_name);
if(fout==NULL){
exit_program(EXIT_CANNOT_OPEN_FILE,file_name);
}

int next_var=16;
for(int i =0;i<num_instructions;i++){
opcode op =0;
if(instructions[i].itype==aType){
  a_instruction*a=&instructions[i].instr.a;
  if (a->is_addr){
    op=a->operand.address;
  }
  else{
    Symbol *sym= symtable_find(a->operand.label);
    if(sym==NULL){
      symtable_insert(a->operand.label,next_var);
      op=next_var++;
    }else{
      op=sym->address;
    }
    free(a->operand.label);
  }
}
else{
  op=instruction_to_opcode(instructions[i].instr.c);
}
fprintf(fout,"%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c\n", OPCODE_TO_BINARY(op));


}
fclose(fout);
}
