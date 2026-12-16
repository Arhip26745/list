#ifndef LIST_HEADER_H
#define LIST_HEADER_H

#include <algorithm>
#include <csetjmp>
#include <cstddef>
#include <cstring>
#include <assert.h>
#include <sys/stat.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <cstdio>

//--------------------------------------------------------------------------------------//
typedef int list_elem;
#define ON_CANARY
#define ON_DEBUG

#ifdef ON_DEBUG
    #define FPRINTF_INFORM(file) fprintf(file, "%s %s %s %d    ", __DATE__, __TIME__, __FILE__, __LINE__)
    #define PRINTF_DBG(...) printf(__VA_ARGS__);
    //  #define PRINTF_DBG(FORMAT, ...) format, __VA_ARGS__);
#else

#endif                                                                                                     
#define VERIFY(RETURN_MACRO)                                                            \
    if (RETURN_MACRO != STACK_OK)                                                       \
        {                                                                               \
            ListDump(stk);                                                             \
            return RETURN_MACRO;                                                        \
        }  
               
const list_elem list_len = 7;

//-------------------------------------------------------------------------------------//


// #define CONST ...
// #define MACRO(A, B) ....

// TODO 1) add macros everywhere
// TODO 2) dump to file
// TODO 3) hash 
// TODO 4) bit manipulation

enum Change
{
    MAX_SIZE                    = 1024,
    LEN_FILE                    = 100,

    //-----------------------------------------------//

    POISON                      = 0x901304,
    LIST_OK                     = 0, 
    ERROR_INDEX                 = 15,
    ERROR_FULL                  = 16,
    ERROR_FILE                  = 17,

};

typedef struct 
{
    list_elem data[list_len];
    int next[list_len];
    int prev[list_len];
    size_t tail;
    size_t head;
    size_t free;
    size_t size;


} list_node_t;

typedef struct struct_list_dump
{
    char png_filename [LEN_FILE];
    char dot_filename [LEN_FILE];
    char time_filename [LEN_FILE];

} SLD;

//-------------------------------------------------------------------------------------//

void ListMakeFailAndRecords(list_node_t* list_node, SLD* file);
list_elem ListDumpDotAndPng(list_node_t* list_node, const SLD* file);
void ListMakeHTML(list_node_t* list_node, const SLD* file_time, FILE* html_file);
int ListMakePngDump(const char* dot_file, const char* png_file);
void ListFprintfHadingDot(FILE* dot_fp, const SLD* file);
void ListFprintfNodesDot(list_node_t* list_node, FILE* dot_fp, const SLD* file);
void ListFPrintfConnectNode(list_node_t* list_node, FILE* dot_fp, const SLD* file);

//-------------------------------------------------------------------------------------//

int ListPushAfter(list_node_t* list_node, list_elem elem, size_t index);
int ListDelete(list_node_t* list_node, size_t index);
void ListInitialize(list_node_t* list_node);


#endif