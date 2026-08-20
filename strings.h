#pragma once
#ifndef STRINGS_H
#define STRINGS_H

typedef struct {
    char* data;
    int len;
} String;

typedef struct {
    char* data;
    int size;
    int len;
} String_Builder;

typedef struct {
    char* delimiter;
    char* data;
    int len;
    int pivot;
} String_Iterator;

typedef struct {
    void* adr;
    int len;
    int line;
    int used;
}Record;


int LenCount(char* string);
String str_wrap(char* cstring);
void sb_init(String_Builder* sb);
void sb_append(String_Builder* sb, char c);
void sb_destroy(String_Builder* sb);
void sb_printf(String_Builder* m, char* format, ...);
void sb_clear(String_Builder* sb);
void str_print(String s);
void NewFree(void* adr);
String_Builder sb_from_string(String s);
void str_println(String string);
String sb_clone_to_string(String_Builder sb);
String str_clone_from_cstring(char* str);
String str_clone(String src);
char* str_clone_to_cstring(String* string);
String str_join(String array[], int n, String sep);
String* str_split(String src, String sep, int* n);
String_Iterator si_create(String src, String delimiter);
int si_next(String_Iterator* s, String* slice);
void si_restart(String_Iterator* s);
String str_trim(String src, String cutset);
void str_destroy(String* src);
void set_allocation_functions(void* (*alloc_func)(size_t x), void (*free_func)(void*));

int mem_error();

int mem_error_line();

void mem_report();
#endif
