#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

//파일 분리
int myfgets_stand(char *Buffer, FILE *fin)
{
int ret_val = 1;
int i;
char ch;
ch = 'x';
if(!fin) return 0;
i = 0;
Buffer[0] = '\0';
while((ch != '\n') && (ch != EOF)) {
	ch = fgetc(fin);
	if(ch == '\n') break;
	if(ch == EOF) { ret_val = 0;  break;}
	else Buffer[i++] = ch;
	}
	Buffer[i] = '\0';

return(ret_val);
}

char *cleanstring_gls1(char *instr)
{
int i;
i = strlen(instr) - 1;
while((instr[i] == ' ') && (i>= 0)) --i;
if(i==-1) { instr[0] = '\0'; return(instr); }
else instr[i+1] = '\0';

while(instr[0] == ' ') instr++;
return(instr);
}
