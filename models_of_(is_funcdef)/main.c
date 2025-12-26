#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<stdbool.h>
#include<ctype.h>

#define MAX_STR 400
#define MAX_WORD 10000
#define MAX_ID 5000


int lines = 1;
int num = 0;

char wait_output_symbol[] = {'<','>','=','!','|','&'};
char output_symbol[] = {';',',','(',')','[',']','{','}','+','-','*','%'};
char *output_symbol_id[] = {"SEMICN","COMMA","LPARENT","RPARENT","LBRACK","RBRACK","LBRACE","RBRACE","PLUS","MINU","MULT","MOD"};
char *output_special[] = {"main","const","int","break","continue","if","else","while","getint","printf","return","void"};
char *output_special_id[] = {"MAINTK","CONSTTK","INTTK","BREAKTK","CONTINUETK","IFTK","ELSETK","WHILETK","GETINTTK","PRINTFTK","RETURNTK","VOIDTK"};
FILE *fp_input;
FILE *fp_output_temp;
FILE *fp_input_temp;//这三个负责词法分析，并且将结果写入两个列表供语法分析使用
//语法分析
FILE *fp_output;
//错误处理
FILE *er_output;
//pcode输出
FILE *pcode_output;

//词法分析所需要的变量以及产生的三个数组列表
char sym_list[MAX_WORD][20];
char word_list[MAX_WORD][MAX_STR];
int lines_list[MAX_WORD];
char temp[MAX_STR * 2];
char temp2[MAX_STR];
char temp1[20];


//保存当前读到的词的序号
int pos;

void nextsym();
void error(char ecode,int line);
int compunit_an();
int is_decl();
int is_constdecl();
int is_btype();
int is_constdef();
int is_constinitval(int flag);
int is_vardecl();
int is_vardef();
int is_initval(int flag);
int is_funcdef();
int is_mainfuncdef();
int is_functype();
int is_funcfparams();
int is_funcfparam();
int is_block(int functyp);
int is_blockitem();
int is_printf();
int is_while();
int is_stmt();
int is_formatstring();
int is_exp();
int is_cond();
int is_lval();
int is_primaryexp();
int is_number();
int is_intconst();
int is_unaryexp();
int is_unaryop();
int is_funcrparams();
int is_mulexp();
int is_addexp();
int is_relexp();
int is_eqexp();
int is_landexp();
int is_lorexp();
int is_constexp();
//pcode part
void update_list();
void push(int i);
int pop();
int stoint(char *s);
void printlist();

//常量部分函数
void cpush(int i);
int cpop();
void eCLDA(int p);
void eCIDX(int p);
void eCIXX(int p);
void eCSTO(int p);
void eCLDC(int p);
void eCLDT();
void eCSUB();
void eCADD();
void eCMUL();
void eCDIV();
void eCMOD();

//pcode part
//记录函数调用层次
int ia[1000];
int iacount = 2;
/*
global_id_count = listcount; —— 已定义的全局符号数快照
global_pcount = plistcount; —— 已生成的 pcode 数快照
*/
//全局符号数量，不包含函数
int global_id_count,global_pcount;//全局pcode数量

int in_func = 0;//指示是否进入了函数定义部分，用于判别global元素数量
int pc;
int is_main = 0;

//函数定义部分参数的数量
int paracount = 0;
//当前函数调用的函数名称
char cur_func[100] = {0};



//只用于区分全局，函数与主函数
int wordlevel = 0;
//用于区分block引起的常变量层次变化
int blocklevel = 0;

int stack[10000];
int top = 0;


struct wnode{
    char name[100];
    int addr;//相对地址
    int type;//0 整数 1 数组 -1 void(函数)
    int obj;//0 常量 1 变量 2 函数 3 参数
    int ref;//在另一张表中的下表
    int level;//变量层次,供识别是否为函数: -1 、全局: 0 、main函数, 函数参数：-2 、函数内变量：1
    int blevel;//对应blocklevel
    int is_dead;//标识符是否已不能访问到，主要是针对block层次变化
};
typedef struct wnode wordlist;

struct anode{
    int type;//0 一维整数 1 二维整数
    int xsize;//一维长度
    int ysize;//二维长度
};
typedef struct anode arraylist;

struct fnode{
    int begin;//函数第一条pcode代码的位置
    int last;//函数最后一个标识符在符号表中的位置
    int paracount;//函数参数的个数
    int size;//局部变量和常量在栈中分配内存单元数
};
typedef struct fnode funclist;

struct pnode{
    int f;//操作码
    int x;//所处函数
    int y;//执行操作所需的数据
    char rem[5];//助记符
};
typedef struct pnode pcodelist;

wordlist list[MAX_ID];
arraylist alist[MAX_ID];
funclist flist[MAX_ID];
pcodelist plist[100000];
//wordlist word;

int listcount = 0;
int alistcount = 0;
int flistcount = 0;
int plistcount = 0;
int wordaddr = 0;


//循环语句相关的break，continue语句解决办法
int in_loop;//记录循环,并且根据值可以知道是几层嵌套
int loop_start[100];//记录循环语句的起始和结束位置的plistcount
int loop_end[100];
int break_point[100];//记录所有break和continue语句的plistcount
int break_num;
int continue_point[100];
int continue_num;


//设置全局变量用来检测是否在分析funcrparams
int in_funcrparams = 0;

//constexp先跑部分，要和全部列表分开，互不影响
//设置全局变量来检测是否在分析constexp
int in_constexp = 0;

int cstack[10000];
int ctop = 9000;

//常量部分需要单独计算
wordlist clist[MAX_ID];//常量列表
arraylist calist[MAX_ID];
pcodelist cplist[10000];

int clistcount = 0;
int calistcount = 0;
int cplistcount = 0;
//常量的地址，此处使用绝对地址
int cwordaddr = 0;


wordlist lookupc(char *name){
    for(int i = clistcount - 1;i >= 0;i--){
        if(clist[i].is_dead == 0 && strcmp(clist[i].name,name) == 0){
            return clist[i];
        }
    }
    printf("const id %s not found\n",name);
}


wordlist lookup(char *name){
    // int a = 0;
    // if(flistcount == 1){
    //     for(int i = listcount - 1;i >= 0;i--){
    //         if(list[i].is_dead == 0 && strcmp(name,list[i].name) == 0){
    //             return list[i];
    //         }
    //     }
    // }
    // else if(flistcount > 1){
    //     for(int i = listcount - 1;i > flist[flistcount - 2].last;i--){
    //         if(list[i].is_dead == 0 && strcmp(name,list[i].name) == 0){
    //             return list[i];
    //         }
    //     }
    // }
    // for(int i = listcount - 1;i >= 0;i--){
    //     if(list[i].level == 0){
    //         if(strcmp(list[i].name,name) == 0){
    //             return list[i];
    //         }
    //     }
    // }
    //printf("%d\n",listcount);
    for(int i = listcount - 1;i >= 0;i--){
        if(list[i].is_dead == 0 && strcmp(list[i].name,name) == 0){
            return list[i];
        }
    }
    printf("%s not found\n",name);
}

wordlist lookupfunc(char *name){
    for(int i = 0;i < listcount;i++){
        if(list[i].obj == 2){
            if(strcmp(list[i].name,name) == 0){
                return list[i];
            }
        }
    }
    printf("%s not found\n",name);
    //return list[0];
}

void update_list(){
    for(int i = listcount - 1;i >= 0;i--){
        if(list[i].blevel > blocklevel){
            list[i].is_dead = 1;
        }
    }
    for(int i = clistcount - 1;i >= 0;i--){
        if(clist[i].blevel > blocklevel){
            clist[i].is_dead = 1;
        }
    }
}


//判断数组中是否存在某字符串，同上(先转化大小写)
int existspecial(char *list[], char *a) {
    int i;
    int index = -1;
    for(i = 0;i < 12;i++) {
        if(strcmp(list[i],a) == 0) {
            index = i;
        }
    }
    return index;
}

int iswaitoutputsymbol(char a) {
    int i;
    for(i = 0;i < 6;i++) {
        if(a == wait_output_symbol[i]) {
            return i;
        }
    }
    return -1;
}
// 判断是否为输出符号
int isoutputsymbol(char a) {
    int i;
    for(i = 0;i < 12;i++) {
        if(a == output_symbol[i]) {
            return i;
        }
    }
    return -1;
}

bool isnotoutputsymbol(char a) {
    if(a == ' ' || a == '\t' || a == '\n' || a == '\f' || a == '\r' || a == '\"') {
        return true;
    }
    return false;
}

bool isint(char *a) {
    int len = strlen(a);
    int j;
    for(j = 0;j < len;j++) {
        if(a[j] < '0' || a[j] > '9') {
            return false;
        }
    }
    return true;
}

bool check_idenfr(char *id){
    int l = strlen(id);
    int i;
    if((id[0] >= 'a') && (id[0] <= 'z')){
        ;
    }else if((id[0] >= 'A') && (id[0] <= 'Z')){
        ;
    }else if(id[0] == '_'){
        ;
    }else{
        printf("id[0] is wrong\n");
        return false;
    }
    for(i = 1;i < l;i++){
        if((id[i] >= 'a') && (id[i] <= 'z')){
            ;
        }else if((id[i] >= 'A') && (id[i] <= 'Z')){
            ;
        }else if(id[i] == '_'){
            ;
        }else if((id[i] >= '0') && (id[i] <= '9')){
            ;
        }else{
            printf("id is wrong\n");
            return false;
        }
    }
    return true;
}

//对取得的字符串进行判断
void judgetoken(char token[]) {
    int index = existspecial(output_special,token);
    //printf("%d\n",index);
    if(strlen(token) == 0) {
        ;
    }else{
        if(index == -1) {
            if(isint(token)) {
                num++;
                fprintf(fp_output_temp,"%s %s\n","INTCON",token);
            }else{
                if(check_idenfr(token)){
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","IDENFR",token);
                }else{
                    exit(1);
                }
            }
        }else{
            num++;
            fprintf(fp_output_temp,"%s %s\n",output_special_id[index],token);
        }
    }
}

void initialtoken(char *token) {
    int i;
    int len;
    len = strlen(token);
    for(i = 0;i < len;i++) {
        token[i] = '\0';
    }
}

void word_an()
{
    int t = 0;
    int index;
    char token[MAX_STR] = {'\0'};
    char read,last_read;
    FILE *output_check;

    fp_input = fopen("testfile.txt","r");
    fp_output_temp = fopen("word_out.txt","w");
    output_check = fopen("word_check.txt","w");


    if(fp_input == NULL || fp_output_temp == NULL ) {
        exit(1);
    }
    //printf("%s\n","start");
    while((read = fgetc(fp_input)) != EOF) {
        if((index = isoutputsymbol(read)) >= 0) {
            //输出
            judgetoken(token);
            initialtoken(token);
            t = 0;
            num++;
            fprintf(fp_output_temp,"%s %c\n",output_symbol_id[index],read);
        }else if(isnotoutputsymbol(read)) {
            judgetoken(token);
            initialtoken(token);
            t = 0;
            switch (read)
            {
            case '\n':
                lines++;
                break;
            case '\"' :
                token[t++] = '\"';
                while ((read = fgetc(fp_input)) != '\"'){
                    token[t++] = read;
                }
                token[t++] = '\"';
                num++;
                fprintf(fp_output_temp,"%s %s\n","STRCON",token);
                initialtoken(token);
                t = 0;
                break;
            default:
                break;
            }
        }else if((index = iswaitoutputsymbol(read)) >= 0) {
            judgetoken(token);
            initialtoken(token);
            t = 0;
            last_read = read;
            read = fgetc(fp_input);
            switch (index)
            {
            case 0 :
                if(read == '=') {
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","LEQ","<=");
                }else{
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","LSS","<");
                    fseek(fp_input,-1,SEEK_CUR);
                }
                break;
            case 1 :
            if(read == '=') {
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","GEQ",">=");
                }else{
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","GRE",">");
                    fseek(fp_input,-1,SEEK_CUR);
                }
                break;
            case 2 :
            if(read == '=') {
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","EQL","==");
                }else{
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","ASSIGN","=");
                    fseek(fp_input,-1,SEEK_CUR);
                }
                break;
            case 3 :
                if(read == '=') {
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","NEQ","!=");
                }else{
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","NOT","!");
                    fseek(fp_input,-1,SEEK_CUR);
                }
                break;
            case 4:
                if(read == '|'){
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","OR","||");
                }else{
                    exit(1);
                }
                break;
            case 5:
                if(read == '&'){
                    num++;
                    fprintf(fp_output_temp,"%s %s\n","AND","&&");
                }else{
                    exit(1);
                }
                break;
            default:
                break;
            }
        }else if(read == '/'){
            judgetoken(token);
            initialtoken(token);
            t = 0;
            read = fgetc(fp_input);
            if(read == '/'){
                while((read = fgetc(fp_input)) != '\n') {
                    ;
                }
                lines++;
            }else if(read == '*'){
                //printf("start\n");
                while((read = fgetc(fp_input)) != EOF){
                    if(read == '\n'){
                        lines++;
                    }
                    if(read == '*'){
                        read = fgetc(fp_input);
                        if(read == '/'){
                            break;
                        }else{
                            fseek(fp_input,-1,SEEK_CUR);
                        }
                    }
                }
            }else{
                num++;
                fprintf(fp_output_temp,"%s %s\n","DIV","/");
                fseek(fp_input,-1,SEEK_CUR);
            }
        }else{
            token[t++] = read;
        }
    }
    fclose(fp_input);
    fclose(fp_output_temp);
    fp_input_temp = fopen("word_out.txt","r");
    for(int i = 0;i < num;i++) {
        char *find;
        fgets(temp,500,fp_input_temp);
        find = strchr(temp,'\n');
        if(find){
            *find = '\0';
        }
        printf("%s\n",temp);
        for (int j = 0; j < 500; j++)
        {
            if(temp[j] == ' '){
                //printf("%d\n",j);
                for(int k = 0;k < j;k++) {
                    temp1[k] = temp[k];
                }
                //printf("%s\n",temp1);
                //sym_list[i] = temp1;
                strcpy(sym_list[i],temp1);
                //printf("%d\n",strcmp(sym_list[i],temp1));
                for(int k = 0;k < strlen(temp) - j - 1;k++){
                    temp2[k] = temp[k + 1 + j];
                }
                printf("%s\n",temp2);
                //word_list[i] = temp2;
                strcpy(word_list[i],temp2);
                //fprintf(fp_output1,"%s %s\n",sym_list[i],word_list[i]);
                memset(temp, 0, sizeof(temp));
                memset(temp1, 0, sizeof(temp1));
                memset(temp2, 0, sizeof(temp2));
                //printf("%d %d %d\n",strlen(temp),strlen(temp1),strlen(temp2));
                break;
            }
        }
    }
    for (int i = 0; i < num; i++)
    {
        fprintf(output_check,"%s %s\n",sym_list[i],word_list[i]);
    }
    fclose(fp_input_temp);
    fclose(output_check);
    //fclose(fp_output1);
    printf("%d\n",lines);
    printf("%d\n",num);
    /*for (i = 0; i < num; i++)
    {
        printf("%s %s\n",sym_list[i],word_list[i]);
    }*/

}

//语法分析
void nextsym(){
    pos = pos + 1;
}

void error(char ecode,int line){
    fprintf(er_output,"%c %d\n",ecode,line);
}

int stoint(char *s){
    int result = 0;
    int l = strlen(s);
    for(int i = 0;i < l;i++){
        result = 10*result + (s[i] - '0');
    }
    return result;
}


//带回溯
int compunit_an(){
    printf("%s\n","start compunit");

    while(1){
        int start = pos;
        if(strcmp(sym_list[pos],"CONSTTK") == 0){
            wordlevel = 0;
            if(!is_decl()) return 0;
        }else if(strcmp(sym_list[pos],"INTTK") == 0){
            nextsym();
            if(strcmp(sym_list[pos],"MAINTK") == 0){
                //printf("%s\n","mainfunc");
                pos = start;
                //printf("%d\n",pos);
                wordlevel = 1;
                if(in_func == 0){
                    in_func = 1;
                    global_id_count = listcount;
                    global_pcount = plistcount;
                }
                if(!is_mainfuncdef()) return 0;
                break;
            }else if(strcmp(sym_list[pos],"IDENFR") == 0){
                nextsym();
                if(strcmp(sym_list[pos],"LPARENT") == 0){
                    pos = start;
                    wordlevel = -2;
                    if(in_func == 0){
                        in_func = 1;
                        global_id_count = listcount;
                        global_pcount = plistcount;
                    }
                    if(!is_funcdef()) return 0;
                }else{
                    pos = start;
                    wordlevel = 0;
                    if(!is_decl()) return 0;
                }
            }
        }else if(strcmp(sym_list[pos],"VOIDTK") == 0){
            wordlevel = -2;
            if(in_func == 0){
                in_func = 1;
                global_id_count = listcount;
                global_pcount = plistcount;
            }
            if(!is_funcdef()) return 0;
        }else{
            return 0;
        }
    }
    fprintf(fp_output,"%s\n","<CompUnit>");
    return 1;
}

int is_decl(){
    if(strcmp(sym_list[pos],"CONSTTK") == 0){
        if(!is_constdecl()) return 0;
    }else if(strcmp(sym_list[pos],"INTTK") == 0){
        if(!is_vardecl()) return 0;
    }else{
        return 0;
    }
    return 1;
    //fprintf(fp_output,"%s\n","<Decl>");
}

int is_constdecl(){
    if(strcmp(sym_list[pos],"CONSTTK") != 0) return 0;

    nextsym();
    if(!is_btype()) return 0;
    if(!is_constdef()) return 0;
    while(strcmp(sym_list[pos],"COMMA") == 0){

        nextsym();
        if(!is_constdef()) return 0;
    }
    if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;

    nextsym();
    fprintf(fp_output,"%s\n","<ConstDecl>");
    return 1;
}

int is_btype(){
    if(strcmp(sym_list[pos],"INTTK") != 0) return 0;

    nextsym();
    return 1;
}

/*flag
1:常量
2:一维数组
3:二维数组
其他:错误
*/
int is_constdef(){
    int arrindex = 0;
    int arrtyp = 0;
    int integer;
    int xsize,ysize;
    if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;
    strcpy(list[listcount].name,word_list[pos]);
    strcpy(clist[clistcount].name,word_list[pos]);
    nextsym();
    if(strcmp(sym_list[pos],"LBRACK") == 0){
        arrtyp = 1;
        nextsym();
        if(!is_constexp()) return 0;
        xsize = cpop();
        printf("xsize is %d\n",xsize);
        if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
        nextsym();
        if(strcmp(sym_list[pos],"LBRACK") == 0){
            arrtyp = 2;
            nextsym();
            if(!is_constexp()) return 0;
            ysize = cpop();
            printf("ysize is %d\n",ysize);
            if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
            nextsym();
            if(strcmp(sym_list[pos],"ASSIGN") != 0) return 0;
            nextsym();
            if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
            nextsym();
            if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
            nextsym();
            if(!is_constexp()) return 0;
            //integer = pop();

            plist[plistcount].f = 0;
            strcpy(plist[plistcount].rem,"LDA");
            plist[plistcount].x = wordlevel;
            plist[plistcount].y = wordaddr;
            plistcount++;

            plist[plistcount].f = 20;
            strcpy(plist[plistcount].rem,"IDX");
            plist[plistcount].y = arrindex;
            arrindex++;
            plistcount++;

            // plist[plistcount].f = 24;
            // strcpy(plist[plistcount].rem,"LDC");
            // plist[plistcount].y = integer;
            // plistcount++;

            plist[plistcount].f = 38;
            strcpy(plist[plistcount].rem,"STO");
            plistcount++;

            cplist[cplistcount].f = 0;
            strcpy(cplist[cplistcount].rem,"CLDA");
            cplist[cplistcount].y = cwordaddr;
            eCLDA(cplistcount);
            cplistcount++;

            cplist[cplistcount].f = 20;
            strcpy(cplist[cplistcount].rem,"CIDX");
            cplist[cplistcount].y = arrindex - 1;
            eCIDX(cplistcount);
            cplistcount++;

            cplist[cplistcount].f = 38;
            strcpy(cplist[cplistcount].rem,"CSTO");
            eCSTO(cplistcount);
            cplistcount++;

            while(strcmp(sym_list[pos],"COMMA") == 0){
                nextsym();
                if(!is_constexp()) return 0;
                //integer = pop();
                plist[plistcount].f = 0;
                strcpy(plist[plistcount].rem,"LDA");
                plist[plistcount].x = wordlevel;
                plist[plistcount].y = wordaddr;
                plistcount++;

                plist[plistcount].f = 20;
                strcpy(plist[plistcount].rem,"IDX");
                plist[plistcount].y = arrindex;
                arrindex++;
                plistcount++;

                // plist[plistcount].f = 24;
                // strcpy(plist[plistcount].rem,"LDC");
                // plist[plistcount].y = integer;
                // plistcount++;

                plist[plistcount].f = 38;
                strcpy(plist[plistcount].rem,"STO");
                plistcount++;

                cplist[cplistcount].f = 0;
                strcpy(cplist[cplistcount].rem,"CLDA");
                cplist[cplistcount].y = cwordaddr;
                eCLDA(cplistcount);
                cplistcount++;

                cplist[cplistcount].f = 20;
                strcpy(cplist[cplistcount].rem,"CIDX");
                cplist[cplistcount].y = arrindex - 1;
                eCIDX(cplistcount);
                cplistcount++;

                cplist[cplistcount].f = 38;
                strcpy(cplist[cplistcount].rem,"CSTO");
                eCSTO(cplistcount);
                cplistcount++;
            }
            if(strcmp(sym_list[pos],"RBRACE") != 0) return 0;
            nextsym();
            while(strcmp(sym_list[pos],"COMMA") == 0) {
                nextsym();
                if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
                nextsym();
                if(!is_constexp()) return 0;
                //integer = pop();

                plist[plistcount].f = 0;
                strcpy(plist[plistcount].rem,"LDA");
                plist[plistcount].x = wordlevel;
                plist[plistcount].y = wordaddr;
                plistcount++;

                plist[plistcount].f = 20;
                strcpy(plist[plistcount].rem,"IDX");
                plist[plistcount].y = arrindex;
                arrindex++;
                plistcount++;

                // plist[plistcount].f = 24;
                // strcpy(plist[plistcount].rem,"LDC");
                // plist[plistcount].y = integer;
                // plistcount++;

                plist[plistcount].f = 38;
                strcpy(plist[plistcount].rem,"STO");
                plistcount++;

                cplist[cplistcount].f = 0;
                strcpy(cplist[cplistcount].rem,"CLDA");
                cplist[cplistcount].y = cwordaddr;
                eCLDA(cplistcount);
                cplistcount++;

                cplist[cplistcount].f = 20;
                strcpy(cplist[cplistcount].rem,"CIDX");
                cplist[cplistcount].y = arrindex - 1;
                eCIDX(cplistcount);
                cplistcount++;

                cplist[cplistcount].f = 38;
                strcpy(cplist[cplistcount].rem,"CSTO");
                eCSTO(cplistcount);
                cplistcount++;

                while(strcmp(sym_list[pos],"COMMA") == 0){
                    nextsym();
                    if(!is_constexp()) return 0;
                    //integer = pop();

                    plist[plistcount].f = 0;
                    strcpy(plist[plistcount].rem,"LDA");
                    plist[plistcount].x = wordlevel;
                    plist[plistcount].y = wordaddr;
                    plistcount++;

                    plist[plistcount].f = 20;
                    strcpy(plist[plistcount].rem,"IDX");
                    plist[plistcount].y = arrindex;
                    arrindex++;
                    plistcount++;

                    // plist[plistcount].f = 24;
                    // strcpy(plist[plistcount].rem,"LDC");
                    // plist[plistcount].y = integer;
                    // plistcount++;

                    plist[plistcount].f = 38;
                    strcpy(plist[plistcount].rem,"STO");
                    plistcount++;

                    cplist[cplistcount].f = 0;
                    strcpy(cplist[cplistcount].rem,"CLDA");
                    cplist[cplistcount].y = cwordaddr;
                    eCLDA(cplistcount);
                    cplistcount++;

                    cplist[cplistcount].f = 20;
                    strcpy(cplist[cplistcount].rem,"CIDX");
                    cplist[cplistcount].y = arrindex - 1;
                    eCIDX(cplistcount);
                    cplistcount++;

                    cplist[cplistcount].f = 38;
                    strcpy(cplist[cplistcount].rem,"CSTO");
                    eCSTO(cplistcount);
                    cplistcount++;
                }
                if(strcmp(sym_list[pos],"RBRACE") != 0) return 0;
                nextsym();
            }
            if(strcmp(sym_list[pos],"RBRACE") != 0) return 0;
            nextsym();
        }
        else if(strcmp(sym_list[pos],"ASSIGN") == 0){
            nextsym();
            if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
            nextsym();
            if(!is_constexp()) return 0;
            //integer = pop();

            plist[plistcount].f = 0;
            strcpy(plist[plistcount].rem,"LDA");
            plist[plistcount].x = wordlevel;
            plist[plistcount].y = wordaddr;
            plistcount++;

            plist[plistcount].f = 20;
            strcpy(plist[plistcount].rem,"IDX");
            plist[plistcount].y = arrindex;
            arrindex++;
            plistcount++;

            // plist[plistcount].f = 24;
            // strcpy(plist[plistcount].rem,"LDC");
            // plist[plistcount].y = integer;
            // plistcount++;

            plist[plistcount].f = 38;
            strcpy(plist[plistcount].rem,"STO");
            plistcount++;

            cplist[cplistcount].f = 0;
            strcpy(cplist[cplistcount].rem,"CLDA");
            cplist[cplistcount].y = cwordaddr;
            eCLDA(cplistcount);
            cplistcount++;

            cplist[cplistcount].f = 20;
            strcpy(cplist[cplistcount].rem,"CIDX");
            cplist[cplistcount].y = arrindex - 1;
            eCIDX(cplistcount);
            cplistcount++;

            cplist[cplistcount].f = 38;
            strcpy(cplist[cplistcount].rem,"CSTO");
            eCSTO(cplistcount);
            cplistcount++;

            while(strcmp(sym_list[pos],"COMMA") == 0){
                nextsym();
                if(!is_constexp()) return 0;
                //integer = pop();

                plist[plistcount].f = 0;    // LDA指令
                strcpy(plist[plistcount].rem,"LDA");
                plist[plistcount].x = wordlevel;
                plist[plistcount].y = wordaddr;
                plistcount++;

                plist[plistcount].f = 20;
                strcpy(plist[plistcount].rem,"IDX");
                plist[plistcount].y = arrindex;
                arrindex++;
                plistcount++;

                // plist[plistcount].f = 24;
                // strcpy(plist[plistcount].rem,"LDC");
                // plist[plistcount].y = integer;
                // plistcount++;

                plist[plistcount].f = 38;
                strcpy(plist[plistcount].rem,"STO");
                plistcount++;

                cplist[cplistcount].f = 0;
                strcpy(cplist[cplistcount].rem,"CLDA");
                cplist[cplistcount].y = cwordaddr;
                eCLDA(cplistcount);
                cplistcount++;

                cplist[cplistcount].f = 20;
                strcpy(cplist[cplistcount].rem,"CIDX");
                cplist[cplistcount].y = arrindex - 1;
                eCIDX(cplistcount);
                cplistcount++;

                cplist[cplistcount].f = 38;
                strcpy(cplist[cplistcount].rem,"CSTO");
                eCSTO(cplistcount);
                cplistcount++;

            }
            if(strcmp(sym_list[pos],"RBRACE") != 0) return 0;
            nextsym();
        }
    }
    else if(strcmp(sym_list[pos],"ASSIGN") == 0){
        nextsym();
        if(!is_constexp()) return 0;
        //integer = pop();

        plist[plistcount].f = 0;
        strcpy(plist[plistcount].rem,"LDA");
        plist[plistcount].x = wordlevel;
        plist[plistcount].y = wordaddr;
        plistcount++;

        // plist[plistcount].f = 24;
        // strcpy(plist[plistcount].rem,"LDC");
        // plist[plistcount].y = integer;
        // plistcount++;

        plist[plistcount].f = 38;
        strcpy(plist[plistcount].rem,"STO");
        plistcount++;

        cplist[cplistcount].f = 0;
        strcpy(cplist[cplistcount].rem,"CLDA");
        cplist[cplistcount].y = cwordaddr;
        eCLDA(cplistcount);
        cplistcount++;

        cplist[cplistcount].f = 38;
        strcpy(cplist[cplistcount].rem,"CSTO");
        eCSTO(cplistcount);
        cplistcount++;
    }

    list[listcount].addr = wordaddr;
    list[listcount].level = wordlevel;
    list[listcount].obj = 0;
    list[listcount].blevel = blocklevel;
    list[listcount].is_dead = 0;
    if(arrtyp == 0){
        list[listcount].type = 0;
        wordaddr++;
    }else if(arrtyp == 1){
        list[listcount].type = 1;
        list[listcount].ref = alistcount;

        alist[alistcount].type = 0;
        alist[alistcount].xsize = xsize;
        wordaddr += alist[alistcount].xsize;
        alistcount++;
    }else if(arrtyp == 2){
        list[listcount].type = 1;
        list[listcount].ref = alistcount;

        alist[alistcount].type = 1;
        alist[alistcount].xsize = xsize;
        alist[alistcount].ysize = ysize;
        wordaddr += alist[alistcount].xsize * alist[alistcount].ysize;
        alistcount++;
    }
    listcount++;

    clist[clistcount].addr = cwordaddr;
    clist[clistcount].blevel = blocklevel;
    clist[clistcount].is_dead = 0;
    if(arrtyp == 0){
        clist[clistcount].type = 0;
        cwordaddr++;
    }else if(arrtyp == 1){
        clist[clistcount].type = 1;
        clist[clistcount].ref = calistcount;

        calist[calistcount].type = 0;
        calist[calistcount].xsize = xsize;
        cwordaddr += calist[calistcount].xsize;
        calistcount++;
    }else if(arrtyp == 2){
        clist[clistcount].type = 1;
        clist[clistcount].ref = calistcount;

        calist[calistcount].type = 1;
        calist[calistcount].xsize = xsize;
        calist[calistcount].ysize = ysize;
        cwordaddr += calist[calistcount].xsize * calist[calistcount].ysize;
        calistcount++;
    }
    clistcount++;

    fprintf(fp_output,"%s\n","<ConstDef>");
    return 1;
}

int is_vardecl(){
    if(!is_btype()) return 0;
    if(!is_vardef()) return 0;
    while(strcmp(sym_list[pos],"COMMA") == 0) {
        nextsym();
        if(!is_vardef()) return 0;
    }
    if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
    nextsym();
    fprintf(fp_output,"%s\n","<VarDecl>");
    return 1;
}

/*flag
1:常量
2:一维数组
3:二维数组
其他:错误
*/
int is_vardef(){
    int xsize,ysize;
    int arrindex = 0;
    int arrtyp = 0;
    int integer = 0;
    if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;
    strcpy(list[listcount].name,word_list[pos]);
    nextsym();
    while(strcmp(sym_list[pos],"LBRACK") == 0){
        arrtyp++;
        nextsym();
        if(!is_constexp()) return 0;
        if(arrtyp == 1){
            xsize = cpop();
            printf("xsize is %d\n",xsize);
        }else if(arrtyp == 2){
            ysize = cpop();
            printf("ysize is %d\n",ysize);
        }
        if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
        nextsym();
    }
    if(strcmp(sym_list[pos],"ASSIGN") == 0){
        //有初始化
        nextsym();
        if(arrtyp == 0){
            if(!is_exp()) return 0;

            //printf("stack[top - 1] %d\n",stack[top]);
            //integer = pop();
            //printf("integer %d\n",integer);

            plist[plistcount].f = 0;
            strcpy(plist[plistcount].rem,"LDA");
            plist[plistcount].x = wordlevel;
            plist[plistcount].y = wordaddr;
            plistcount++;

            // plist[plistcount].f = 24;
            // strcpy(plist[plistcount].rem,"LDC");
            // plist[plistcount].y = integer;
            // plistcount++;

            plist[plistcount].f = 38;
            strcpy(plist[plistcount].rem,"STO");
            plistcount++;
        }
        else if(arrtyp == 1){
            if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
            nextsym();
            if(!is_exp()) return 0;
            //integer = pop();

            plist[plistcount].f = 0;
            strcpy(plist[plistcount].rem,"LDA");
            plist[plistcount].x = wordlevel;
            plist[plistcount].y = wordaddr;
            plistcount++;

            plist[plistcount].f = 20;
            strcpy(plist[plistcount].rem,"IDX");
            plist[plistcount].y = arrindex;
            arrindex++;
            plistcount++;

            // plist[plistcount].f = 24;
            // strcpy(plist[plistcount].rem,"LDC");
            // plist[plistcount].y = integer;
            // plistcount++;

            plist[plistcount].f = 38;
            strcpy(plist[plistcount].rem,"STO");
            plistcount++;

            while(strcmp(sym_list[pos],"COMMA") == 0){
                nextsym();
                if(!is_exp()) return 0;
                //integer = pop();

                plist[plistcount].f = 0;
                strcpy(plist[plistcount].rem,"LDA");
                plist[plistcount].x = wordlevel;
                plist[plistcount].y = wordaddr;
                plistcount++;

                plist[plistcount].f = 20;
                strcpy(plist[plistcount].rem,"IDX");
                plist[plistcount].y = arrindex;
                arrindex++;
                plistcount++;

                // plist[plistcount].f = 24;
                // strcpy(plist[plistcount].rem,"LDC");
                // plist[plistcount].y = integer;
                // plistcount++;

                plist[plistcount].f = 38;
                strcpy(plist[plistcount].rem,"STO");
                plistcount++;
            }
            if(strcmp(sym_list[pos],"RBRACE") != 0) return 0;
            nextsym();
        }
        else if(arrtyp == 2){
            if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
            nextsym();

            if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
            nextsym();
            if(!is_exp()) return 0;
            //integer = pop();

            plist[plistcount].f = 0;
            strcpy(plist[plistcount].rem,"LDA");
            plist[plistcount].x = wordlevel;
            plist[plistcount].y = wordaddr;
            plistcount++;

            plist[plistcount].f = 20;
            strcpy(plist[plistcount].rem,"IDX");
            plist[plistcount].y = arrindex;
            arrindex++;
            plistcount++;

            // plist[plistcount].f = 24;
            // strcpy(plist[plistcount].rem,"LDC");
            // plist[plistcount].y = integer;
            // plistcount++;

            plist[plistcount].f = 38;
            strcpy(plist[plistcount].rem,"STO");
            plistcount++;

            while(strcmp(sym_list[pos],"COMMA") == 0){
                nextsym();
                if(!is_exp()) return 0;
                //integer = pop();

                plist[plistcount].f = 0;
                strcpy(plist[plistcount].rem,"LDA");
                plist[plistcount].x = wordlevel;
                plist[plistcount].y = wordaddr;
                plistcount++;

                plist[plistcount].f = 20;
                strcpy(plist[plistcount].rem,"IDX");
                plist[plistcount].y = arrindex;
                arrindex++;
                plistcount++;

                // plist[plistcount].f = 24;
                // strcpy(plist[plistcount].rem,"LDC");
                // plist[plistcount].y = integer;
                // plistcount++;

                plist[plistcount].f = 38;
                strcpy(plist[plistcount].rem,"STO");
                plistcount++;
            }
            if(strcmp(sym_list[pos],"RBRACE") != 0) return 0;
            nextsym();
            while(strcmp(sym_list[pos],"COMMA") == 0){
                nextsym();
                if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
                nextsym();
                if(!is_exp()) return 0;
                //integer = pop();

                plist[plistcount].f = 0;
                strcpy(plist[plistcount].rem,"LDA");
                plist[plistcount].x = wordlevel;
                plist[plistcount].y = wordaddr;
                plistcount++;

                plist[plistcount].f = 20;
                strcpy(plist[plistcount].rem,"IDX");
                plist[plistcount].y = arrindex;
                arrindex++;
                plistcount++;

                // plist[plistcount].f = 24;
                // strcpy(plist[plistcount].rem,"LDC");
                // plist[plistcount].y = integer;
                // plistcount++;

                plist[plistcount].f = 38;
                strcpy(plist[plistcount].rem,"STO");
                plistcount++;

                while(strcmp(sym_list[pos],"COMMA") == 0){
                    nextsym();
                    if(!is_exp()) return 0;
                    //integer = pop();

                    plist[plistcount].f = 0;
                    strcpy(plist[plistcount].rem,"LDA");
                    plist[plistcount].x = wordlevel;
                    plist[plistcount].y = wordaddr;
                    plistcount++;

                    plist[plistcount].f = 20;
                    strcpy(plist[plistcount].rem,"IDX");
                    plist[plistcount].y = arrindex;
                    arrindex++;
                    plistcount++;

                    // plist[plistcount].f = 24;
                    // strcpy(plist[plistcount].rem,"LDC");
                    // plist[plistcount].y = integer;
                    // plistcount++;

                    plist[plistcount].f = 38;
                    strcpy(plist[plistcount].rem,"STO");
                    plistcount++;
                }
                if(strcmp(sym_list[pos],"RBRACE") != 0) return 0;
                nextsym();
            }
            if(strcmp(sym_list[pos],"RBRACE") != 0) return 0;
            nextsym();
        }
    }
    list[listcount].addr = wordaddr;
    list[listcount].obj = 1;
    list[listcount].level = wordlevel;
    list[listcount].blevel = blocklevel;
    list[listcount].is_dead = 0;
    if(arrtyp == 0){
        list[listcount].type = 0;
        wordaddr++;
    }else if(arrtyp == 1){
        list[listcount].type = 1;
        list[listcount].ref = alistcount;

        alist[alistcount].type = 0;
        alist[alistcount].xsize = xsize;
        //printf("%s xsize is %d\n",list[listcount].name,xsize);
        wordaddr += alist[alistcount].xsize;
        alistcount++;
    }else if(arrtyp == 2){
        list[listcount].type = 1;
        list[listcount].ref = alistcount;

        alist[alistcount].type = 1;
        alist[alistcount].xsize = xsize;
        //printf("%s xsize is %d\n",list[listcount].name,xsize);
        alist[alistcount].ysize = ysize;
        //printf("%s ysize is %d\n",list[listcount].name,ysize);
        wordaddr += alist[alistcount].xsize * alist[alistcount].ysize;
        alistcount++;
    }
    listcount++;
    fprintf(fp_output,"%s\n","<VarDef>");
    return 1;
}

int is_funcdef(){
    int functyp;
    if((functyp = is_functype()) == 0) return 0;
    if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;

    strcpy(list[listcount].name,word_list[pos]);
    // 函数的信息存入符号表
    list[listcount].level = -1;
    list[listcount].blevel = blocklevel;
    list[listcount].obj = 2;
    // 根据函数类型设置符号表中的类型字段
    if(functyp == 1){
        list[listcount].type = -1;
    }else if(functyp == 2){
        list[listcount].type = 0;
    }
    list[listcount].ref = flistcount;
    listcount++;

    nextsym();

    wordaddr = 0;

    if(strcmp(sym_list[pos],"LPARENT") != 0) return 0;
    nextsym();
    if(strcmp(sym_list[pos],"RPARENT") == 0){
        nextsym();

        int plist_tmp = plistcount;
        int pos_tmp = pos;

        blocklevel++;
        flist[flistcount].paracount = 0;
        flist[flistcount].begin = plistcount;
        if(!is_block(functyp)) return 0;
        flist[flistcount].last = listcount - 1;
        flist[flistcount].size = wordaddr;
        flistcount++;
        blocklevel--;
        update_list();
    }else if(strcmp(sym_list[pos],"INTTK") == 0){

        blocklevel++;

        if(!is_funcfparams()) return 0;
        printf("after funcfparams wordaddr is %d\n",wordaddr);
        printf("My name is Ethan Lee and ID is 202312561\n");
        if(strcmp(sym_list[pos],"RPARENT") != 0) return 0;
        nextsym();

        flist[flistcount].paracount = paracount;
        flist[flistcount].begin = plistcount;
        if(!is_block(functyp)) return 0;
        flist[flistcount].last = listcount - 1;
        flist[flistcount].size = wordaddr;
        flistcount++;
        blocklevel--;
        update_list();
    }else{
        return 0;
    }
    fprintf(fp_output,"%s\n","<FuncDef>");
    return 1;
}

int is_mainfuncdef(){
    if(strcmp(sym_list[pos],"INTTK") != 0) return 0;
    nextsym();
    if(strcmp(sym_list[pos],"MAINTK") != 0) return 0;
    nextsym();
    if(strcmp(sym_list[pos],"LPARENT") != 0) return 0;
    nextsym();
    if(strcmp(sym_list[pos],"RPARENT") != 0) return 0;
    nextsym();

    is_main = 1;
    wordaddr = 0;
    flist[flistcount].begin = plistcount;
    if(!is_block(2)) return 0;
    flist[flistcount].last = listcount - 1;
    flist[flistcount].size = wordaddr;
    flistcount++;
    fprintf(fp_output,"%s\n","<MainFuncDef>");
    return 1;
}
/*
1:void类型
2:int类型
*/
int is_functype(){
    if(strcmp(sym_list[pos],"VOIDTK") == 0) {
        nextsym();
        fprintf(fp_output,"%s\n","<FuncType>");
        return 1;
    }
    else if(strcmp(sym_list[pos],"INTTK") == 0) {
        nextsym();
        fprintf(fp_output,"%s\n","<FuncType>");
        return 2;
    }
    else return 0;
}

int is_funcfparams(){
    paracount = 0;
    if(!is_funcfparam()) return 0;
    paracount++;
    while(strcmp(sym_list[pos],"COMMA") == 0) {
        nextsym();
        if(!is_funcfparam()) return 0;
        paracount++;
    }
    fprintf(fp_output,"%s\n","<FuncFParams>");
    return 1;
}

int is_funcfparam(){
    int flag = 0;
    int ysize;
    if(!is_btype()) return 0;
    if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;
    strcpy(list[listcount].name,word_list[pos]);
    nextsym();
    if(strcmp(sym_list[pos],"LBRACK") == 0){
        flag++;
        nextsym();
        if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
        nextsym();
        if(strcmp(sym_list[pos],"LBRACK") == 0){
            flag++;
            nextsym();
            if(!is_constexp()) return 0;
            ysize = cpop();
            if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
            nextsym();
        }
    }
    list[listcount].addr = wordaddr;
    list[listcount].level = -2;
    list[listcount].blevel = blocklevel;
    if(flag == 0){
        list[listcount].type = 0;
        wordaddr++;
    }else if(flag == 1 ){
        list[listcount].type = 1;
        wordaddr++;
    }else if( flag == 2){
        list[listcount].ref = alistcount;
        list[listcount].type = 1;

        alist[alistcount].type = 1;
        alist[alistcount].ysize = ysize;
        wordaddr++;
        alistcount++;
    }
    list[listcount].obj = 3;
    listcount++;
    fprintf(fp_output,"%s\n","<FuncFParam>");
    return 1;
}
/*
这两段 C 语言函数是递归下降语法分析器的核心模块，
专门用于解析编程语言中的「代码块（Block）」和「代码块项（BlockItem）」，
本质是通过递归调用匹配语法规则，
同时处理「无返回值函数的 return 语句补全」这一语法约束。
*/
//参数指示block所属有返回值函数还是无返回值函数
//1 无返回值 2 有返回值 0 普通语句中的block
//目的是为了补全无返回值函数中可能缺少return语句导致无法结束
int is_block(int functyp){
    if(strcmp(sym_list[pos],"LBRACE") != 0) return 0;
    nextsym();
    while(strcmp(sym_list[pos],"RBRACE") != 0){
        if(!is_blockitem()) return 0;
    }
    if(functyp == 1){
        plist[plistcount].f = 32;
        strcpy(plist[plistcount].rem,"EXP");
        plistcount++;
    }
    nextsym();
    fprintf(fp_output,"%s\n","<Block>");
    return 1;
}
int is_blockitem(){
    if(strcmp(sym_list[pos],"CONSTTK") == 0 || strcmp(sym_list[pos],"INTTK") == 0){
        if(!is_decl()) return 0;
    }else{
        if(!is_stmt()) return 0;
    }
    //fprintf(fp_output,"%s\n","<BlockItem>");
    return 1;
}

int is_printf(){
    //printf语句会导致栈顶增加，因为要输出的表达式会存入栈中并且并未弹出
    char tmp_str[MAX_STR] = {0};
    int len;
    int exp_num = 0;
    if(strcmp(sym_list[pos],"PRINTFTK") != 0) return 0;
    nextsym();
    if(strcmp(sym_list[pos],"LPARENT") != 0) return 0;
    nextsym();
    if(!is_formatstring()) return 0;
    strcpy(tmp_str,word_list[pos - 1]);
    len = strlen(tmp_str);
    //printf("%s %d\n",tmp_str,len);
    while(strcmp(sym_list[pos],"COMMA") == 0) {
        nextsym();
        if(!is_exp()) return 0;
        exp_num++;
    }
    printf("there are %d exp to print\n",exp_num);
    //printf("there are %d exp to print\n",exp_num);
    for(int i = 1;i < len - 1;i++){
        if(tmp_str[i] == 37 && tmp_str[i+1] == 100){
            plist[plistcount].f = 29;
            strcpy(plist[plistcount].rem,"WRW");
            //printf("in WRW top is %d\n",top);
            plist[plistcount].y = -1 * exp_num;
            exp_num--;
            plistcount++;
            i++;
        }else if(tmp_str[i] == 92 && tmp_str[i+1] == 110){
            plist[plistcount].f = 28;
            strcpy(plist[plistcount].rem,"WRC");
            plist[plistcount].y = 0;
            plistcount++;
            i++;
        }else{
            plist[plistcount].f = 28;
            strcpy(plist[plistcount].rem,"WRC");
            plist[plistcount].y = (int) tmp_str[i];
            plistcount++;
        }
    }
    //printf("there are %d exp left to print\n",exp_num);
    if(strcmp(sym_list[pos],"RPARENT") != 0) return 0;
    nextsym();
    if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
    nextsym();
    return 1;
}


int is_while(){
    int tmp,tmp1;
    if(strcmp(sym_list[pos],"WHILETK") != 0) return 0;
    nextsym();
    if(strcmp(sym_list[pos],"LPARENT") != 0) return 0;
    nextsym();

    tmp1 = plistcount;

    if(!is_cond()) return 0;

    plist[plistcount].f = 11;
    strcpy(plist[plistcount].rem,"JPC");
    tmp = plistcount;
    plistcount++;

    if(strcmp(sym_list[pos],"RPARENT") != 0) return 0;
    nextsym();

    in_loop++;
    loop_start[in_loop - 1] = tmp1;

    if(!is_stmt()) return 0;



    plist[plistcount].f = 10;
    strcpy(plist[plistcount].rem,"JMP");
    plist[plistcount].y = tmp1;
    plistcount++;
    plist[tmp].y = plistcount;


    loop_end[in_loop - 1] = plistcount;

    for(int i = 0;i < break_num;i++){
        if(break_point[i] >= loop_start[in_loop - 1] &&
        break_point[i] < loop_end[in_loop - 1]){
            plist[break_point[i]].y = loop_end[in_loop - 1];
            //将已分配好对应循环的break语句排除出去
            break_point[i] = -2;
        }
    }

    for(int i = 0;i < continue_num;i++){
        if(continue_point[i] >= loop_start[in_loop - 1] &&
        continue_point[i] < loop_end[in_loop - 1]){
            plist[continue_point[i]].y = loop_start[in_loop - 1];
            //将已分配好对应循环的continue语句排除出去
            continue_point[i] = -2;
        }
    }


    in_loop--;

    loop_start[in_loop] = -1;
    loop_end[in_loop] = -1;

    return 1;
}



/*

递归下降语法分析器的核心语句处理模块。
根据当前的Token类型，选择相应的语法规则进行解析，
如处理各种语句，包括复合语句、条件语句、循环语句、跳转语句、返回语句、打印语句和表达式语句。
匹配成功则递归调用相应的子解析函数，并生成相应的中间代码指令。
*/


int is_stmt(){
    int start = pos;
    if(strcmp(sym_list[pos],"LBRACE") == 0){
        blocklevel++;
        if(!is_block(0)) return 0;
        blocklevel--;
        update_list();
    }else if(strcmp(sym_list[pos],"IFTK") == 0){
        nextsym();
        if(strcmp(sym_list[pos],"LPARENT") != 0) return 0;
        nextsym();
        if(!is_cond()) return 0;

        int tmp,tmp1;
        plist[plistcount].f = 11;
        strcpy(plist[plistcount].rem,"JPC");
        tmp = plistcount;
        plistcount++;

        if(strcmp(sym_list[pos],"RPARENT") != 0) return 0;
        nextsym();
        if(!is_stmt()) return 0;

        plist[plistcount].f = 10;
        strcpy(plist[plistcount].rem,"JMP");
        tmp1 = plistcount;
        plistcount++;
        plist[tmp].y = plistcount;

        if(strcmp(sym_list[pos],"ELSETK") == 0){
            nextsym();
            if(!is_stmt()) return 0;
        }

        plist[tmp1].y = plistcount;
    }else if(strcmp(sym_list[pos],"WHILETK") == 0){
        if(!is_while()) return 0;
    }else if(strcmp(sym_list[pos],"BREAKTK") == 0){
        nextsym();
        if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
        nextsym();

        plist[plistcount].f = 10;
        strcpy(plist[plistcount].rem,"JMP");
        break_point[break_num++] = plistcount;
        //break_point = plistcount;
        //plist[plistcount].y = loop_end;
        plistcount++;

    }else if(strcmp(sym_list[pos],"CONTINUETK") == 0){
        nextsym();
        if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
        nextsym();

        plist[plistcount].f = 10;
        strcpy(plist[plistcount].rem,"JMP");
        continue_point[continue_num++] = plistcount;

        //plist[plistcount].y = loop_start;
        plistcount++;

    }else if(strcmp(sym_list[pos],"RETURNTK") == 0){
        nextsym();
        int exp_flag = 0;
        if(strcmp(sym_list[pos],"SEMICN") == 0){
            nextsym();
        }else{
            if(!is_exp()) return 0;
            exp_flag = 1;
            if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
            nextsym();
        }
        if(is_main == 1){
            plist[plistcount].f = 31;
            strcpy(plist[plistcount].rem,"HLT");
            plistcount++;
        }
        if(exp_flag == 0){
            plist[plistcount].f = 32;
            strcpy(plist[plistcount].rem,"EXP");
            plistcount++;
        }else if(exp_flag ==1){
            plist[plistcount].f = 33;
            strcpy(plist[plistcount].rem,"EXF");
            plistcount++;
        }
    }else if(strcmp(sym_list[pos],"PRINTFTK") == 0){
        if(!is_printf()) return 0;
    }else if(strcmp(sym_list[pos],"SEMICN") == 0){
        nextsym();
    }else if(strcmp(sym_list[pos],"IDENFR") == 0){//带回溯
        nextsym();
        //函数调用，属于exp
        if(strcmp(sym_list[pos],"LPARENT") == 0){
            pos = start;
            if(!is_exp()) return 0;
            if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
            nextsym();
        }else{
            //exp语句中不会出现ASSIGN符号
            int assign_exist = 0;
            // while(strcmp(sym_list[pos],"SEMICN") != 0){
            //     if(strcmp(sym_list[pos],"ASSIGN") == 0){
            //         assign_exist = 1;
            //         break;
            //     }
            //     nextsym();
            // }
            pos = start;
            if(is_lval()){
                if(strcmp(sym_list[pos],"ASSIGN") == 0){
                    assign_exist = 1;
                }
            }
            pos = start;
            //赋值语句以及读语句
            if(assign_exist == 1){

                int flag = 1;
                if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;
                wordlist word = lookup(word_list[pos]);

                if(word.obj == 3 && word.type == 1){
                    plist[plistcount].f = 2;
                    strcpy(plist[plistcount].rem,"LSA");
                    plist[plistcount].x = word.level;
                    plist[plistcount].y = word.addr;
                    plistcount++;
                }else{
                    plist[plistcount].f = 0;
                    strcpy(plist[plistcount].rem,"LDA");
                    plist[plistcount].x = word.level;
                    plist[plistcount].y = word.addr;
                    plistcount++;
                }

                nextsym();
                while(strcmp(sym_list[pos],"LBRACK") == 0) {
                    flag++;
                    nextsym();
                    if(!is_exp()) return 0;
                    if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
                    nextsym();
                }
                if(flag == 2){
                    plist[plistcount].f = 20;
                    strcpy(plist[plistcount].rem,"IDX");
                    plist[plistcount].y = -1;
                    plistcount++;
                }else if(flag == 3){
                    plist[plistcount].f = 21;
                    strcpy(plist[plistcount].rem,"IXX");
                    plist[plistcount].x = alist[word.ref].ysize;
                    plist[plistcount].y = -1;
                    plistcount++;
                }
                if(strcmp(sym_list[pos],"ASSIGN") != 0) return 0;
                nextsym();
                if(strcmp(sym_list[pos],"GETINTTK") == 0){
                    nextsym();
                    if(strcmp(sym_list[pos],"LPARENT") != 0) return 0;
                    nextsym();
                    if(strcmp(sym_list[pos],"RPARENT") != 0) return 0;
                    nextsym();
                    if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
                    nextsym();

                    plist[plistcount].f = 27;
                    strcpy(plist[plistcount].rem,"RED");
                    plistcount++;

                    plist[plistcount].f = 38;
                    strcpy(plist[plistcount].rem,"STO");
                    plist[plistcount].y = 1;
                    plistcount++;

                }else{
                    if(!is_exp()) return 0;

                    plist[plistcount].f = 38;
                    strcpy(plist[plistcount].rem,"STO");
                    plist[plistcount].y = 1;
                    plistcount++;

                    if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
                    nextsym();
                }
            }else{//表达式语句
                if(!is_exp()) return 0;
                if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
                nextsym();
            }
        }
    }else{
        if(!is_exp()) return 0;
        if(strcmp(sym_list[pos],"SEMICN") != 0) return 0;
        nextsym();
    }
    fprintf(fp_output,"%s\n","<Stmt>");
    return 1;
}


// 解析pringf语句中的格式字符串
int is_formatstring(){
    if(strcmp(sym_list[pos],"STRCON") != 0) return 0;
    nextsym();
    //fprintf(fp_output,"%s\n","<FormatString>");
    return 1;
}
// 解析表达式(算术)
int is_exp(){
    if(!is_addexp()) return 0;
     fprintf(fp_output,"%s\n","<Exp>");
    return 1;
}
// 解析条件表达式(逻辑)
int is_cond(){
    if(!is_lorexp()) return 0;
    fprintf(fp_output,"%s\n","<Cond>");
    return 1;
}
/*
左值解析模块
1:常量
2:一维数组
3:二维数组
*/
int is_lval(){
    int flag = 1;
    if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;
    nextsym();
    while(strcmp(sym_list[pos],"LBRACK") == 0) {
        flag++;
        nextsym();
        if(!is_exp()) return 0;
        if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
        nextsym();
    }
    fprintf(fp_output,"%s\n","<LVal>");
    return flag;
}

int is_primaryexp(){
    if(strcmp(sym_list[pos],"LPARENT") == 0){
        nextsym();
        if(!is_exp()) return 0;
        if(strcmp(sym_list[pos],"RPARENT") != 0) return 0;
        nextsym();
    }else if(strcmp(sym_list[pos],"IDENFR") == 0){
        //if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;
        int start = pos;
        if(in_constexp){
            int flag = 1;
            wordlist cword = lookupc(word_list[pos]);

            cplist[cplistcount].f = 0;
            strcpy(cplist[cplistcount].rem,"CLDA");
            cplist[cplistcount].y = cword.addr;
            eCLDA(cplistcount);
            cplistcount++;

            nextsym();
            while(strcmp(sym_list[pos],"LBRACK") == 0) {
                flag++;
                nextsym();
                if(!is_exp()) return 0;
                if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
                nextsym();
            }


            if(flag == 2){
                cplist[cplistcount].f = 20;
                strcpy(cplist[cplistcount].rem,"CIDX");
                cplist[cplistcount].y = -1;
                eCIDX(cplistcount);
                cplistcount++;
            }else if(flag == 3){
                cplist[cplistcount].f = 21;
                strcpy(cplist[cplistcount].rem,"CIXX");
                cplist[cplistcount].x = calist[cword.ref].ysize;
                cplist[cplistcount].y = -1;
                eCIXX(cplistcount);
                cplistcount++;
            }

            cplist[cplistcount].f = 34;
            strcpy(cplist[cplistcount].rem,"CLDT");
            eCLDT();
            cplistcount++;
        }



        int flag = 1;
        pos = start;
        wordlist word = lookup(word_list[pos]);

        if(in_funcrparams){
            if(word.obj == 3 && word.type == 1){
                plist[plistcount].f = 3;
                strcpy(plist[plistcount].rem,"LSR");
                plist[plistcount].x = word.level;
                plist[plistcount].y = word.addr;
                plistcount++;
            }else{
                plist[plistcount].f = 1;
                strcpy(plist[plistcount].rem,"LDR");
                plist[plistcount].x = word.level;
                plist[plistcount].y = word.addr;
                plistcount++;
            }
        }else{
            if(word.obj == 3 && word.type == 1){
                plist[plistcount].f = 2;
                strcpy(plist[plistcount].rem,"LSA");
                plist[plistcount].x = word.level;
                plist[plistcount].y = word.addr;
                plistcount++;
            }else{
                plist[plistcount].f = 0;
                strcpy(plist[plistcount].rem,"LDA");
                plist[plistcount].x = word.level;
                plist[plistcount].y = word.addr;
                plistcount++;
            }
        }

        nextsym();
        while(strcmp(sym_list[pos],"LBRACK") == 0) {
            flag++;
            nextsym();
            if(!is_exp()) return 0;
            if(in_constexp){
                //删除由于在常量表达式期间exp产生的压入cstack的元素
                cpop();
            }
            if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
            nextsym();
        }

        if(flag == 2){
            plist[plistcount].f = 20;
            strcpy(plist[plistcount].rem,"IDX");
            plist[plistcount].y = -1;
            plistcount++;
        }else if(flag == 3){
            plist[plistcount].f = 21;
            strcpy(plist[plistcount].rem,"IXX");
            //printf("%s yszie is %d\n",word.name,alist[word.ref].ysize);
            plist[plistcount].x = alist[word.ref].ysize;
            plist[plistcount].y = -1;
            plistcount++;
        } 

        plist[plistcount].f = 34;
        strcpy(plist[plistcount].rem,"LDT");
        plistcount++;

    }else if(strcmp(sym_list[pos],"INTCON") == 0){
        if(!is_number()) return 0;

        int str_num = stoint(word_list[pos - 1]);

        if(in_constexp){
            cplist[cplistcount].f = 24;
            strcpy(cplist[cplistcount].rem,"CLDC");
            cplist[cplistcount].y = str_num;
            eCLDC(cplistcount);
            cplistcount++;
        }

        plist[plistcount].f = 24;
        strcpy(plist[plistcount].rem,"LDC");
        plist[plistcount].y = str_num;
        plistcount++;

    }else{
        return 0;
    }
    fprintf(fp_output,"%s\n","<PrimaryExp>");
    return 1;
}

int is_number(){
    if(!is_intconst()) return 0;
    fprintf(fp_output,"%s\n","<Number>");
    return 1;
}

int is_intconst(){
    if(strcmp(sym_list[pos],"INTCON") != 0) return 0;
    nextsym();
    //fprintf(fp_output,"%s\n","<IntConst>");
    return 1;
}
// 解析一元表达式
int is_unaryexp(){
    //保存一下全局变量pos的值，方便之后回溯
    int start = pos;
    if(strcmp(sym_list[pos],"LPARENT") == 0 ||
    strcmp(sym_list[pos],"INTCON") == 0){
        if(!is_primaryexp()) return 0;
    }else if(strcmp(sym_list[pos],"IDENFR") == 0){
        nextsym();
        if(strcmp(sym_list[pos],"LPARENT") == 0){

            int tmp;
            strcpy(cur_func,word_list[pos - 1]);
            
            printlist();

            wordlist func = lookupfunc(word_list[pos - 1]);
            
            plist[plistcount].f = 18;
            strcpy(plist[plistcount].rem,"MKS");
            plist[plistcount].x = func.type;
            tmp = plistcount;
            plistcount++;

            nextsym();
            if(strcmp(sym_list[pos],"RPARENT") == 0){
                nextsym();
            }else{
                if(!is_funcrparams()) return 0;
                if(strcmp(sym_list[pos],"RPARENT") != 0) return 0;
                nextsym();
                //printf("func_call done in\n");
            }

            //printf("func is %s\n",func.name);
            plist[plistcount].f = 19;
            strcpy(plist[plistcount].rem,"CAL");
            plist[plistcount].x = flist[func.ref].size;
            //plist[plistcount].x = 10;
            plist[plistcount].y = flist[func.ref].begin;

            for(int i = 0;i < plistcount;i++){
                if(plist[i].f == 19 && plist[i].y == flist[func.ref].begin){
                    plist[i].x = flist[func.ref].size;
                }
            }





            plistcount++;
            plist[tmp].y = plistcount;

            //printf("func_call done\n");

        }else{
            pos = start;
            if(!is_primaryexp()) return 0;
        }
    }else if(strcmp(sym_list[pos],"PLUS") == 0||
    strcmp(sym_list[pos],"MINU") == 0 ||
    strcmp(sym_list[pos],"NOT") == 0){
        if(strcmp(sym_list[pos],"NOT") == 0){
            nextsym();
            if(!is_unaryexp()) return 0;

            plist[plistcount].f = 35;
            strcpy(plist[plistcount].rem,"NOT");
            plistcount++;

        }else{
            int first_op = 1;//识别出连续的正负号
            while(strcmp(sym_list[pos],"PLUS") == 0||
            strcmp(sym_list[pos],"MINU") == 0){
                if(strcmp(sym_list[pos],"PLUS") == 0){
                    first_op *= 1;
                }else if(strcmp(sym_list[pos],"MINU") == 0){
                    first_op *= -1;
                }
                nextsym();
            }
            if(!is_unaryexp()) return 0;

            //push(first_op);

            if(in_constexp){
                cplist[cplistcount].f = 24;
                strcpy(cplist[cplistcount].rem,"CLDC");
                cplist[cplistcount].y = first_op;
                eCLDC(cplistcount);
                cplistcount++;

                cplist[cplistcount].f = 57;
                strcpy(cplist[cplistcount].rem,"CMUL");
                eCMUL();
                cplistcount++;
            }

            plist[plistcount].f = 24;
            strcpy(plist[plistcount].rem,"LDC");
            plist[plistcount].y = first_op;
            plistcount++;

            plist[plistcount].f = 57;
            strcpy(plist[plistcount].rem,"MUL");
            plistcount++;

        }
        // if(!is_unaryop()) return 0;
        // if(!is_unaryexp()) return 0;
    }else{
        return 0;
    }
    fprintf(fp_output,"%s\n","<UnaryExp>");
    return 1;
}
/*
1:plus
2:minu
3:not
*/
// 解析一元运算符
int is_unaryop(){
    if(strcmp(sym_list[pos],"PLUS") == 0){
        nextsym();
        fprintf(fp_output,"%s\n","<UnaryOp>");
        return 1;
    }else if(strcmp(sym_list[pos],"MINU") == 0){
        nextsym();
        fprintf(fp_output,"%s\n","<UnaryOp>");
        return 2;
    }else if(strcmp(sym_list[pos],"NOT") == 0){
        nextsym();
        fprintf(fp_output,"%s\n","<UnaryOp>");
        return 3;
    }else{
        return 0;
    }
}
// 解析函数实参
int is_funcrparams(){
    in_funcrparams++;

    int func_pos = 0;
    int func_fparamcount = 0;

    int func_rparamcount = 0;

    printf("cur_func is %s\n",cur_func);
    for(int i = 0;i < listcount;i++){
        if(list[i].obj == 2 && strcmp(list[i].name,cur_func) == 0){
            func_pos = i;
            func_fparamcount = flist[list[i].ref].paracount;
            printf("%s has %d params\n",cur_func,func_fparamcount);
            break;
        }
    }

    if(list[func_pos + func_rparamcount + 1].type != 0){
        printf("the %dth param is list\n",func_rparamcount + 1);
        
        
        if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;
        wordlist word = lookup(word_list[pos]);

        // plist[plistcount].f = 1;
        // strcpy(plist[plistcount].rem,"LDR");
        // plist[plistcount].x = word.level;
        // plist[plistcount].y = word.addr;
        // plistcount++;
        if(word.obj == 3 && word.type == 1){
            plist[plistcount].f = 3;
            strcpy(plist[plistcount].rem,"LSR");
            plist[plistcount].x = word.level;
            plist[plistcount].y = word.addr;
            plistcount++;
        }else{
            plist[plistcount].f = 1;
            strcpy(plist[plistcount].rem,"LDR");
            plist[plistcount].x = word.level;
            plist[plistcount].y = word.addr;
            plistcount++;
        }
        
        nextsym();

        if(strcmp(sym_list[pos],"LBRACK") == 0){
            nextsym();
            if(!is_exp()) return 0;

            plist[plistcount].f = 22;
            strcpy(plist[plistcount].rem,"ISX");
            plist[plistcount].x = alist[word.ref].ysize;
            plist[plistcount].y = -1;
            plistcount++;
            if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
            nextsym();
        }

    }else{
        if(!is_exp()) return 0;
    }
    func_rparamcount++;

    while(strcmp(sym_list[pos],"COMMA") == 0){
        nextsym();
        if(list[func_pos + func_rparamcount + 1].type != 0){
            printf("the %dth param is list\n",func_rparamcount + 1);
            
            if(strcmp(sym_list[pos],"IDENFR") != 0) return 0;
            wordlist word = lookup(word_list[pos]);

            // plist[plistcount].f = 1;
            // strcpy(plist[plistcount].rem,"LDR");
            // plist[plistcount].x = word.level;
            // plist[plistcount].y = word.addr;
            // plistcount++;
            if(word.obj == 3 && word.type == 1){
                plist[plistcount].f = 3;
                strcpy(plist[plistcount].rem,"LSR");
                plist[plistcount].x = word.level;
                plist[plistcount].y = word.addr;
                plistcount++;
            }else{
                plist[plistcount].f = 1;
                strcpy(plist[plistcount].rem,"LDR");
                plist[plistcount].x = word.level;
                plist[plistcount].y = word.addr;
                plistcount++;
            }
        
            nextsym();

            if(strcmp(sym_list[pos],"LBRACK") == 0){
                nextsym();
                if(!is_exp()) return 0;

                plist[plistcount].f = 22;
                strcpy(plist[plistcount].rem,"ISX");
                plist[plistcount].x = alist[word.ref].ysize;
                plist[plistcount].y = -1;
                plistcount++;
                if(strcmp(sym_list[pos],"RBRACK") != 0) return 0;
                nextsym();
            }
        }else{
            if(!is_exp()) return 0;
        }
        func_rparamcount++;
    }
    if(func_rparamcount != func_fparamcount){
        printf("funcrparams count wrong!\n");
        return 0;
    }else{
        printf("funcrparams count right!\n");
    }
    in_funcrparams--;
    printf("in_funcrparams %d\n",in_funcrparams);
    fprintf(fp_output,"%s\n","<FuncRParams>");
    return 1;
}
// 解析乘法表达式
int is_mulexp(){
    int mul_op = 0;
    if(!is_unaryexp()) return 0;
    while(strcmp(sym_list[pos],"MULT") ==0 ||
    strcmp(sym_list[pos],"DIV") ==0 ||
    strcmp(sym_list[pos],"MOD") ==0){
        fprintf(fp_output,"%s\n","<MulExp>");

        if(strcmp(sym_list[pos],"MULT") == 0){
            mul_op = 1;
        }else if(strcmp(sym_list[pos],"DIV") == 0){
            mul_op = 2;
        }else if(strcmp(sym_list[pos],"MOD") == 0){
            mul_op = 3;
        }

        nextsym();
        if(!is_unaryexp()) return 0;

        if(in_constexp){
            if(mul_op == 1){
                cplist[cplistcount].f = 57;
                strcpy(cplist[cplistcount].rem,"CMUL");
                eCMUL();
                cplistcount++;
            }else if(mul_op == 2){
                cplist[cplistcount].f = 58;
                strcpy(cplist[cplistcount].rem,"CDIV");
                eCDIV();
                cplistcount++;
            }else if(mul_op == 3){
                cplist[cplistcount].f = 59;
                strcpy(cplist[cplistcount].rem,"CMOD");
                eCMOD();
                cplistcount++;
            }
        }

        if(mul_op == 1){
            plist[plistcount].f = 57;
            strcpy(plist[plistcount].rem,"MUL");
            plistcount++;
        }else if(mul_op == 2){
            plist[plistcount].f = 58;
            strcpy(plist[plistcount].rem,"DIV");
            plistcount++;
        }else if(mul_op == 3){
            plist[plistcount].f = 59;
            strcpy(plist[plistcount].rem,"MOD");
            plistcount++;
        }
    }
    fprintf(fp_output,"%s\n","<MulExp>");
    return 1;
}
// 解析加法表达式
int is_addexp(){
    int add_op = 0;
    if(!is_mulexp()) return 0;
    while(strcmp(sym_list[pos],"PLUS") ==0 ||
    strcmp(sym_list[pos],"MINU") ==0){
        fprintf(fp_output,"%s\n","<AddExp>");

        if(strcmp(sym_list[pos],"PLUS") == 0){
            add_op = 1;
        }else if(strcmp(sym_list[pos],"MINU") == 0){
            add_op = 2;
        }

        nextsym();
        if(!is_mulexp()) return 0;

        if(in_constexp){
            if(add_op == 1){
                cplist[cplistcount].f = 52;
                strcpy(cplist[cplistcount].rem,"CADD");
                eCADD();
                cplistcount++;
            }else if(add_op == 2){
                cplist[cplistcount].f = 53;
                strcpy(cplist[cplistcount].rem,"CSUB");
                eCSUB();
                cplistcount++;
            }
        }

        if(add_op == 1){
            plist[plistcount].f = 52;
            strcpy(plist[plistcount].rem,"ADD");
            plistcount++;
        }else if(add_op == 2){
            plist[plistcount].f = 53;
            strcpy(plist[plistcount].rem,"SUB");
            plistcount++;
        }
    }
    fprintf(fp_output,"%s\n","<AddExp>");
    return 1;
}
// 解析关系表达式
int is_relexp(){
    int rel_op = 0;
    if(!is_addexp()) return 0;
    while(strcmp(sym_list[pos],"LSS") ==0 ||
    strcmp(sym_list[pos],"LEQ") ==0 ||
    strcmp(sym_list[pos],"GRE") ==0 ||
    strcmp(sym_list[pos],"GEQ") ==0){
        fprintf(fp_output,"%s\n","<RelExp>");

        if(strcmp(sym_list[pos],"LSS") == 0){
            rel_op = 1;
        }else if(strcmp(sym_list[pos],"LEQ") == 0){
            rel_op = 2;
        }else if(strcmp(sym_list[pos],"GRE") == 0){
            rel_op = 3;
        }else if(strcmp(sym_list[pos],"GEQ") == 0){
            rel_op = 4;
        }

        nextsym();
        if(!is_addexp()) return 0;

        if(rel_op == 1){

            plist[plistcount].f = 47;
            strcpy(plist[plistcount].rem,"LSS");
            plistcount++;
        }else if(rel_op == 2){
            plist[plistcount].f = 48;
            strcpy(plist[plistcount].rem,"LER");
            plistcount++;
        }else if(rel_op == 3){
            plist[plistcount].f = 49;
            strcpy(plist[plistcount].rem,"GRT");
            plistcount++;
        }else if(rel_op == 4){
            plist[plistcount].f = 50;
            strcpy(plist[plistcount].rem,"GEQ");
            plistcount++;
        }

    }
    fprintf(fp_output,"%s\n","<RelExp>");
    return 1;
}
// 解析等值表达式
int is_eqexp(){
    int eq_op = 0;
    if(!is_relexp()) return 0;
    while(strcmp(sym_list[pos],"EQL") ==0 ||
    strcmp(sym_list[pos],"NEQ") ==0){
        fprintf(fp_output,"%s\n","<EqExp>");

        if(strcmp(sym_list[pos],"EQL") == 0){
            eq_op = 1;
        }else if(strcmp(sym_list[pos],"NEQ") == 0){
            eq_op = 2;
        }

        nextsym();
        if(!is_relexp()) return 0;

        if(eq_op == 1){
            plist[plistcount].f = 45;
            strcpy(plist[plistcount].rem,"EQL");
            plistcount++;
        }else if(eq_op == 2){
            plist[plistcount].f = 46;
            strcpy(plist[plistcount].rem,"NEQ");
            plistcount++;
        }

    }
    fprintf(fp_output,"%s\n","<EqExp>");
    return 1;
}
// 解析逻辑与表达式
int is_landexp(){
    int tmp[100];
    int tmp_num = 0;
    for(int i = 0;i < 100;i++){
        tmp[i] = -1;
    }
    if(!is_eqexp()) return 0;

    plist[plistcount].f = 13;
    strcpy(plist[plistcount].rem,"JPF");
    tmp[tmp_num++] = plistcount;
    plistcount++;

    while(strcmp(sym_list[pos],"AND") ==0){
        fprintf(fp_output,"%s\n","<LAndExp>");
        nextsym();
        if(!is_eqexp()) return 0;

        plist[plistcount].f = 56;
        strcpy(plist[plistcount].rem,"AND");
        plistcount++;

        plist[plistcount].f = 13;
        strcpy(plist[plistcount].rem,"JPF");
        tmp[tmp_num++] = plistcount;
        plistcount++;

    }
    for(int i = 0;i < tmp_num;i++){
        if(tmp[i] != -1){
            plist[tmp[i]].y = plistcount;
        }
    }
    fprintf(fp_output,"%s\n","<LAndExp>");
    return 1;
}
// 解析逻辑或表达式
int is_lorexp(){
    int tmp[100];
    int tmp_num = 0;
    for(int i = 0;i < 100;i++){
        tmp[i] = -1;
    }
    if(!is_landexp()) return 0;

    plist[plistcount].f = 12;
    strcpy(plist[plistcount].rem,"JPT");
    tmp[tmp_num++] = plistcount;
    plistcount++;

    while(strcmp(sym_list[pos],"OR") == 0){
        fprintf(fp_output,"%s\n","<LOrExp>");
        nextsym();
        if(!is_landexp()) return 0;

        plist[plistcount].f = 51;
        strcpy(plist[plistcount].rem,"ORR");
        plistcount++;

        plist[plistcount].f = 12;
        strcpy(plist[plistcount].rem,"JPT");
        tmp[tmp_num++] = plistcount;
        plistcount++;

    }
    for(int i = 0;i < tmp_num;i++){
        if(tmp[i] != -1){
            plist[tmp[i]].y = plistcount;
        }
    }
    fprintf(fp_output,"%s\n","<LOrExp>");
    return 1;
}
// 解析常量表达式
int is_constexp(){
    in_constexp++;
    if(!is_addexp()) return 0;
    in_constexp--;
    fprintf(fp_output,"%s\n","<ConstExp>");
    return 1;
}
// 常量栈push和pop操作
void cpush(int i){
    cstack[ctop] = i;
    ctop++;
}
int cpop(){
    ctop--;
    return cstack[ctop];
}
// 常量加载指令实现
// 加载常量地址
void eCLDA(int p){
    cpush(cplist[p].y);
}

// 一维数组下标计算
void eCIDX(int p){
    int initaddr,addr;
    if(cplist[p].y >= 0) addr = cplist[p].y;
    else addr = cpop();
    initaddr = cpop();
    cpush(initaddr + addr);
}
void eCIXX(int p){
    int addr,index1,initaddr;
    if(cplist[p].y >= 0) addr = cplist[p].y;
    else{
        addr = cpop();
        index1 = cpop();
        addr += index1 * cplist[p].x;
    }
    initaddr = cpop();
    cpush(initaddr + addr);
}
// 常量存储指令实现
void eCSTO(int p){
    int content,addr;
    if(cplist[p].y == 1){
        content = cpop();
        addr = cpop();
    }else{
        addr = cpop();
        content = cpop();
    }
    cstack[addr] = content;
}
// 加载常量值
void eCLDC(int p){
    cpush(cplist[p].y);
}
// 加载常量数据
void eCLDT(){
    int a = cpop();
    cpush(cstack[a]);
}
// 常量算术运算指令实现
void eCSUB(){
    int a  =cpop();
    int b = cpop();
    cpush(b - a);
}

void eCADD(){
    int a = cpop();
    int b = cpop();
    cpush(a + b);
}

void eCMUL(){
    int a = cpop();
    int b = cpop();
    cpush(b * a);
}

void eCDIV(){
    int a = cpop();
    int b = cpop();
    cpush(b / a);
}

void eCMOD(){
    int a = cpop();
    int b = cpop();
    cpush(b % a);
}


void push(int i){
    stack[top] = i;
    top++;
}

int pop(){
    top--;
    return stack[top];
}
/*
这个 init() 函数是编译器 “栈帧空间初始化” 的核心函数，
核心作用是：
在程序运行前（或函数调用前），
根据符号表（list）中记录的全局变量、局部变量、数组等信息，
计算并分配运行时栈（stack）的总空间大小，
同时标记关键栈地址（全局变量区结束地址）。
*/
void init(){
    int aa;
    ia[0] = 0;
    printf("begore init top is %d\n",top);
    for(int i = 0;i < listcount;i++){
        if(list[i].level == 0){
            if(list[i].type == 0){
                top++;
            }else if(list[i].type == 1){
                aa = list[i].ref;
                if(alist[aa].type == 0){
                    top += alist[aa].xsize;
                }else{
                    top += alist[aa].xsize * alist[aa].ysize;
                }
            }
        }
    }
    ia[1] = top;
    for(int i = 0;i < listcount;i++){
        if(list[i].level != 0){
            if(list[i].obj == 0 ||
            list[i].obj == 1){
                if(list[i].type == 0){
                    top++;
                }else if(list[i].type == 1){
                    aa = list[i].ref;
                    if(alist[aa].type == 0){
                        top += alist[aa].xsize;
                    }else{
                        top += alist[aa].xsize * alist[aa].ysize;
                    }
                }
            }else if(list[i].obj == 3){
                top++;
            }
        }
    }
    printf("after init top is %d\n",top);
}
// 加载变量地址
void eLDA(int p){
    int l;
    if(plist[p].x < 0) l = ia[iacount - 1];
    else l = ia[plist[p].x];
    push(l + plist[p].y);
}
// 加载变量值

void eLSA(int p){
    int l;
    if(plist[p].x < 0) l = ia[iacount - 1];
    else l = ia[plist[p].x];
    push(stack[l + plist[p].y]);
}
// 获取当前函数调用中的MKS指令数量
int get_MKS_num(int p){
    int result = 0;
    for(int i = 0;i <= p;i++){
        if(strcmp(plist[i].rem,"MKS") == 0){
            result++;
        }else if(strcmp(plist[i].rem,"CAL") == 0){
            result--;
        }
    }
    if(result <= 0){
        printf("get MKS num wrong! not in func_call!\n");
        exit(0);
    }
    return result;
}

// 加载变量地址（支持嵌套函数调用）
void eLDR(int p){
    int l;
    int MKS_num = get_MKS_num(p);
    if(plist[p].x < 0) l = ia[iacount - MKS_num - 1];
    else l = ia[plist[p].x];
    push(l + plist[p].y);
}
// 加载变量值（支持嵌套函数调用）
void eLSR(int p){
    int l;
    int MKS_num = get_MKS_num(p);
    if(plist[p].x < 0) l = ia[iacount - MKS_num - 1];
    else l = ia[plist[p].x];
    push(stack[l + plist[p].y]);
}

// 无条件跳转
void eJMP(int p){
    pc = plist[p].y - 1;
}
// 有条件跳转
void eJPC(int p){
    int a = pop();
    if(!a) eJMP(p);
}
// 有条件跳转
void eJPF(int p){
    int a = stack[top - 1];
    //printf("JPF %d\n",stack[top - 1]);
    if(a == 0) eJMP(p);
}

void eJPT(int p){
    int a = stack[top - 1];
    //printf("JPT %d\n",stack[top - 1]);
    if(a != 0) eJMP(p);
}

void eCAL(int p){
    //iacount++;
    int a = plist[p].x;
    int b = plist[p].y;
    top += a;
    pc = b - 1;
}

void eMKS(int p){
    if(plist[p].x != -1){
        top++;
    }
    push(plist[p].y);
    ia[iacount] = top;
    iacount++;
}

void eEXP(){
    top = ia[iacount - 1];
    iacount--;
    pc = pop() - 1;
}

void eEXF(){
    int a = pop();
    top = ia[iacount - 1];
    iacount--;
    stack[top - 2] = a;
    pc = pop() - 1;
}

void eIDX(int p){
    int initaddr,addr;
    if(plist[p].y >= 0) addr = plist[p].y;
    else addr = pop();
    initaddr = pop();
    push(initaddr + addr);
}

void eIXX(int p){
    int addr,index1,initaddr;
    if(plist[p].y >= 0) addr = plist[p].y;
    else{
        addr = pop();
        index1 = pop();
        addr += plist[p].x * index1;
    }
    initaddr = pop();
    push(initaddr + addr);
}

void eISX(int p){
    int x,initaddr;
    x = pop();
    initaddr = pop();
    push(initaddr + x * plist[p].x);
}
// 加载常量值
void eLDC(int p){
    push(plist[p].y);
}

void eRED(){
    int a;
    scanf("%d",&a);
    push(a);
}
void eWRC(int p){
    if(plist[p].y == 0){
        fprintf(pcode_output,"\n");
        printf("\n");
    }else{
        fprintf(pcode_output,"%c",(char)plist[p].y);
        printf("%c",(char)plist[p].y);
    }
}

void eWRW(int p){
    fprintf(pcode_output,"%d",stack[top + plist[p].y]);
    printf("%d",stack[top + plist[p].y]);
    for(int i = top + plist[p].y;i < top;i++){
        stack[i] = stack[i + 1];
    }
    top--;
}

void eNOT(){
    int a = pop();
    if(a == 0){
        push(1);
    }else{
        push(0);
    }
}

void eSTO(int p){
    int content,addr;
    if(plist[p].y == 1){
        content = pop();
        addr = pop();
    }else{
        addr = pop();
        content = pop();
    }
    stack[addr] = content;
}

void eEQL(){
    int a = pop();
    int b = pop();
    if(a == b){
        push(1);
    }else{
        push(0);
    }
}

void eNEQ(){
    int a = pop();
    int b = pop();
    if(a != b){
        push(1);
    }else{
        push(0);
    }
}

void eLSS(){
    int a = pop();
    int b = pop();
    if(b < a){
        push(1);
    }else{
        push(0);
    }
}

void eLER(){
    int a = pop();
    int b = pop();
    if(b <= a){
        push(1);
    }else{
        push(0);
    }
}

void eGRT(){
    int a = pop();
    int b = pop();
    if(b > a){
        push(1);
    }else{
        push(0);
    }
}

void eGEQ(){
    int a = pop();
    int b = pop();
    //printf("a b in GEQ is %d %d\n",a,b);
    if(b >= a){
        //printf("geq push(1)\n");
        push(1);
    }else{
        //printf("geq push(0)\n");
        push(0);
    }
}

void eAND(){
    int a = pop();
    int b = pop();
    //push(a && b);
    if(a != 0 && b != 0){
        push(1);
    }else{
        push(0);
    }
}

void eORR(){
    int a = pop();
    int b = pop();
    //push(a || b);
    //printf("a b in orr is %d %d\n",a,b);
    if(a == 0 && b == 0){
        push(0);
    }else{
        push(1);
    }
}

void eADD(){
    int a = pop();
    int b = pop();
    push(a + b);
}

void eSUB(){
    int a = pop();
    int b = pop();
    push(b - a);
}

void eMUL(){
    int a = pop();
    int b = pop();
    push(a * b);
}

void eDIV(){
    int a = pop();
    int b = pop();
    push(b/a);
}

void eMOD(){
    int a = pop();
    int b = pop();
    push(b%a);
}

void eLDT(){
    int a = pop();
    push(stack[a]);
}

void run(){
    int stop_flag = 0;

    for(pc = 0;pc < global_pcount;pc++){
        switch(plist[pc].f){
            case 0:
                eLDA(pc);
                break;
            case 1:
                eLDR(pc);
                break;
            case 2:
                eLSA(pc);
                break;
            case 3:
                eLSR(pc);
                break;
            case 10:
                eJMP(pc);
                break;
            case 11:
                eJPC(pc);
                break;
            case 12:
                eJPT(pc);
                break;
            case 13:
                eJPF(pc);
                break;
            case 20:
                eIDX(pc);
                break;
            case 24:
                eLDC(pc);
                break;
            case 38:
                eSTO(pc);
                break;
            case 32:
                eEXP();
                break;
            case 28:
                eWRC(pc);
                break;
            case 29:
                eWRW(pc);
                break;
            case 31:
                stop_flag = 1;
                break;
            case 33:
                eEXF();
                break;
            case 21:
                eIXX(pc);
                break;
            case 22:
                eISX(pc);
                break;
            case 27:
                eRED();
                break;
            case 34:
                eLDT();
                break;
            case 18:
                eMKS(pc);
                break;
            case 19:
                eCAL(pc);
                break;
            case 57:
                eMUL();
                break;
            case 58:
                eDIV();
                break;
            case 59:
                eMOD();
                break;
            case 52:
                eADD();
                break;
            case 53:
                eSUB();
                break;
            case 47:
                eLSS();
                break;
            case 48:
                eLER();
                break;
            case 49:
                eGRT();
                break;
            case 50:
                eGEQ();
                break;
            case 45:
                eEQL();
                break;
            case 46:
                eNEQ();
                break;
            case 56:
                eAND();
                break;
            case 51:
                eORR();
                break;
            case 35:
                eNOT();
                break;
        }
        if(stop_flag == 1) break;
    }

    for(pc = flist[flistcount - 1].begin;pc < plistcount;pc++){
        switch(plist[pc].f){
            case 0:
                eLDA(pc);
                break;
            case 1:
                eLDR(pc);
                break;
            case 2:
                eLSA(pc);
                break;
            case 3:
                eLSR(pc);
                break;
            case 10:
                eJMP(pc);
                break;
            case 11:
                eJPC(pc);
                break;
            case 12:
                eJPT(pc);
                break;
            case 13:
                eJPF(pc);
                break;
            case 20:
                eIDX(pc);
                break;
            case 24:
                eLDC(pc);
                break;
            case 38:
                eSTO(pc);
                break;
            case 32:
                eEXP();
                break;
            case 28:
                eWRC(pc);
                break;
            case 29:
                eWRW(pc);
                break;
            case 31:
                stop_flag = 1;
                break;
            case 33:
                eEXF();
                break;
            case 21:
                eIXX(pc);
                break;
            case 22:
                eISX(pc);
                break;
            case 27:
                eRED();
                break;
            case 34:
                eLDT();
                break;
            case 18:
                eMKS(pc);
                break;
            case 19:
                eCAL(pc);
                break;
            case 57:
                eMUL();
                break;
            case 58:
                eDIV();
                break;
            case 59:
                eMOD();
                break;
            case 52:
                eADD();
                break;
            case 53:
                eSUB();
                break;
            case 47:
                eLSS();
                break;
            case 48:
                eLER();
                break;
            case 49:
                eGRT();
                break;
            case 50:
                eGEQ();
                break;
            case 45:
                eEQL();
                break;
            case 46:
                eNEQ();
                break;
            case 56:
                eAND();
                break;
            case 51:
                eORR();
                break;
            case 35:
                eNOT();
                break;
        }
        if(stop_flag == 1) break;
    }

}

void printpcode(){
    FILE *pcode = fopen("pcode.txt","w");
    for(int i = 0;i < plistcount;i++){
        fprintf(pcode,"%d %s %d %d\n",i,plist[i].rem,plist[i].x,plist[i].y);
    }
    fclose(pcode);
}

void printcpcode(){
    FILE *cpcode = fopen("cpcode.txt","w");
    for(int i = 0;i < cplistcount;i++){
        fprintf(cpcode,"%d %s %d %d\n",i,cplist[i].rem,cplist[i].x,cplist[i].y);
    }
    fclose(cpcode);
}

void printlist(){
    FILE *listfile = fopen("list.txt","w");
    for(int i = 0;i < listcount;i++){
        fprintf(listfile,"%s %d %d\n",list[i].name,list[i].type,list[i].obj);
    }
    fclose(listfile);
}

int main()
{
    word_an();
    fp_output = fopen("output.txt","w");
    er_output = fopen("error.txt","w");
    pcode_output = fopen("pcoderesult.txt","w");
    pos = 0;
    //re_def_num = 0;
    //void_def_num = 0;
    compunit_an();
    printf("plistcount %d\n",plistcount);
    printf("listcount %d\n",listcount);
    printf("global_id_count %d\n",global_id_count);
    printf("global_pcount %d\n",global_pcount);
    printf("break_num %d\n",break_num);
    printf("continue_num %d\n",continue_num);
    int break_or_continue_wrong = 0;
    for(int i = 0;i < break_num;i++){
        if(break_point[i] != -2){
            printf("the %dth break not assigned\n",i + 1);
            break_or_continue_wrong = 1;
            break;
        }
    }
    for(int i = 0;i < continue_num;i++){
        if(continue_point[i] != -2){
            printf("the %dth continue not assigned\n",i + 1);
            break_or_continue_wrong = 1;
            break;
        }
    }
    if(!break_or_continue_wrong){
        printf("all break and continue are assiged\n");
    }

    init();
    printpcode();
    printcpcode();
    printlist();
    /*
    至此完成了从源代码到中间代码的编译过程，
    接下来开始解释执行中间代码
    */
    run();
    printf("%s\n","DONE");
    fclose(fp_output);
    fclose(er_output);
    fclose(pcode_output);
    return 0;
}
