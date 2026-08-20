    #include <stdio.h>
    #include <string.h>
    #include <stdarg.h>
    #include <stdlib.h>

    #include "strings.h"

    static int mem_error_flag = 0;
    static int mem_error_in_line = 0;
    static void* (*alloc_fn)(size_t) = NULL;
    static void (*free_fn)(void*) = NULL;
    static Record record_list[2048];
    static int record_number = 0;
    
    void set_allocation_functions(void* (*alloc_func)(size_t x), void (*free_func)(void*)) {
        alloc_fn = alloc_func;
        free_fn = free_func;
    }

    /* ----- MEM ------*/

    int mem_error() {
        return mem_error_flag;
    }

    int mem_error_line() {
        return mem_error_in_line;
    }

    void mem_report() {
        printf("addr\t\tbytes\tline\n");
        for (int i = 0; i < record_number; i++) {
            if (record_list[i].used) {
                printf("%p\t%i\t%i\n",
                    record_list[i].adr,
                    record_list[i].len,
                    record_list[i].line);
            }
        }
    }

    void* NewAlloc(int size, int line) {
        Record record;
        if (alloc_fn == NULL) {
            return NULL;
        }
        void* adr = alloc_fn(size);
        record.adr = adr;
        record.len = size;
        record.line = line;
        record.used = 1;
        record_list[record_number] = record;
        record_number++;
        return adr;
    }

    void NewFree(void* adr) {
        if (adr == NULL) {
            return;
        }
        for (int i = 0; i < record_number; i++) {
            if (record_list[i].adr == adr) {
                #ifdef MEM_CHECK
                if (record_list[i].used == 0) {
                    printf("Double free detected! Address: %p, Allocation Line: %d\n",
                        adr, record_list[i].line);
                    assert(0 && "Double free detected");
                }
                #endif
                record_list[i].used = 0;
                break;
            }
        }
        if (free_fn != NULL) { free_fn(adr); }
    }

    /* ----- HELPERS ------*/

    int LenCount(char* string) {
        int counter = 0;
        while (string[counter] != '\0') {
            counter++;
        }
        return counter;
    }

    void sb_string_to_string(String_Builder* m, char* val) {
        int i = 0;
        while (val[i] != '\0') {
            sb_append(m, val[i]);
            i++;
        }
    }

    void StringAppend(String* string, char c) {
        string->data[string->len] = c;
        string->len++;
    }

    void sb_String_to_string(String_Builder* m, String string) {
        for (int i = 0; i < string.len; i++) {
            sb_append(m, string.data[i]);
        }
    }

    void sb_int_to_string(String_Builder* m, int val) {
        char buf[32];
        int i = 0;
        if (val < 0) {
            sb_append(m, '-');
            val = -val;
        }
        if (val == 0) {
            sb_append(m, '0');
            return;
        }
        while (val > 0) {
            int digit = val % 10;
            buf[i] = digit + '0';
            i++;
            val = val / 10;
        }
        for (int k = i - 1; k >= 0; k--) {
            sb_append(m, buf[k]);
        }
    }

    void sb_double_to_string(String_Builder* m, double number) {
        double new_number = number;
        sb_int_to_string(m, (int)number);
        sb_append(m, '.');
        int val = (int)new_number;
        new_number = new_number - (double)val;
        new_number = new_number + 0.0000005;
        for (int i = 0; i < 6; i++) {
            new_number = new_number * 10;
            val = (int)new_number;
            sb_append(m, val + '0');
            new_number = new_number - val;
        }
    }

    void sb_append(String_Builder* sb, char c) {
        if (sb->len + 1 >= sb->size)
        {
            char* new_data = NULL;
            int new_size = (sb->size == 0) ? 16 : sb->size * 2;
            if (alloc_fn != NULL && new_size != 0)
            {
                new_data = NewAlloc(new_size, __LINE__);
            }
            if (new_data == NULL) {
                if (!mem_error_flag)
                {
                    mem_error_flag = 1;
                    mem_error_in_line = __LINE__;

                }
                return;
            }
            for (int i = 0; i < sb->len; i++) {
                new_data[i] = sb->data[i];
            }
            if (sb->data) {
                NewFree(sb->data);
            }
            sb->data = new_data;
            sb->size = new_size;
        }
        sb->data[sb->len] = c;
        sb->len++;
    }

    void str_print(String s) {
        for (int i = 0; i < s.len; i++) {
            printf("%c", s.data[i]);
        }
        printf("\n");
    }

    /* -----  STRING BUILDER ----- */

    void sb_init(String_Builder* sb) {
        sb->data = NULL;
        sb->len = 0;
        sb->size = 0;
    }

    String_Builder sb_from_string(String s) {
        String_Builder sb;
        sb_init(&sb);
        sb.len = s.len + 1;

        if (alloc_fn == NULL) {
            if (!mem_error_flag) { mem_error_flag = 1; mem_error_in_line = __LINE__; }
            sb.len = 0;
            sb.data = NULL;
            return sb;
        }

        sb.data = NewAlloc(s.len + 1, __LINE__);

        if (sb.data == NULL) {
            if (!mem_error_flag) { mem_error_flag = 1; mem_error_in_line = __LINE__; }
            sb.len = 0;
            sb.data = NULL;
            return sb;
        }
        for (int i = 0; i < sb.len; i++) {
            sb.data[i] = s.data[i];
        }
        sb.size = s.len + 1;
        sb.data[s.len] = '\0';
        sb.len = s.len;
        return sb;
    }

    void sb_clear(String_Builder* sb) {
        sb->len = 0;
    }

    void sb_destroy(String_Builder* sb) {
        if (sb->data != NULL && free_fn != NULL) {
            NewFree(sb->data);
        }
        sb->data = NULL;
        sb->size = 0;
        sb->len = 0;
    }

    void sb_printf(String_Builder* m, char* format, ...) {
        va_list args;
        va_start(args, format);
        for (int i = 0; i < LenCount(format); i++) {
            if (format[i] == '#') {
                i++;
                if (format[i] == 'i') {
                    int val = va_arg(args, int);
                    sb_int_to_string(m, val);
                }
                else if (format[i] == 's') {
                    char* val = va_arg(args, char*);
                    sb_string_to_string(m, val);
                }
                else if (format[i] == 'c') {
                    char val = (char)va_arg(args, int);
                    sb_append(m, val);
                }
                else if (format[i] == 'f') {
                    double val = va_arg(args, double);
                    sb_double_to_string(m, val);
                }
                else if (format[i] == 'S') {
                    String val = va_arg(args, String);
                    sb_String_to_string(m, val);
                }
            }
            else {
                sb_append(m, format[i]);
            }
        }
        va_end(args);
    }

    String sb_clone_to_string(String_Builder sb) {
        String new_string;
        new_string.len = sb.len;

        if (alloc_fn == NULL) {
            if (!mem_error_flag) { mem_error_flag = 1; mem_error_in_line = __LINE__; }
            new_string.len = 0;
            new_string.data = NULL;
            return new_string;
        }
        new_string.data = (char*)NewAlloc(sb.len + 1, __LINE__);

        if (new_string.data == NULL) {
            if (!mem_error_flag) { mem_error_flag = 1; mem_error_in_line = __LINE__; }
            new_string.len = 0;
            new_string.data = NULL;
            return new_string;
        }

        for (int i = 0; i < sb.len; i++) {
            new_string.data[i] = sb.data[i];
        }
        new_string.data[sb.len] = '\0';
        return new_string;
    }   

    /* ----- STRING -----*/

    String str_clone_from_cstring(char* str) {
        String new_string;
        if (str == NULL) {
            new_string.len = 0;
        }
        else
        {
            new_string.len = LenCount(str);
        }
        if (alloc_fn == NULL) {
            if (!mem_error_flag) { mem_error_flag = 1; mem_error_in_line = __LINE__; }
            new_string.len = 0;
            new_string.data = NULL;
            return new_string;
        }
        new_string.data = NewAlloc(new_string.len + 1, __LINE__);

        if (new_string.data == NULL) {

            if (!mem_error_flag) { mem_error_flag = 1; mem_error_in_line = __LINE__; }
            new_string.len = 0;
            new_string.data = NULL;
            return new_string;
        }
        for (int i = 0; i < new_string.len; i++) {
            new_string.data[i] = str[i];
        }
        new_string.data[new_string.len] = '\0';
        return new_string;
    }

    char* str_clone_to_cstring(String* string) {
        if (string == NULL) return NULL;
        char* new_string = NewAlloc(string->len + 1, __LINE__);
        for (int i = 0; i < string->len; i++) {
            new_string[i] = string->data[i];
        }
        new_string[string->len] = '\0';
        return new_string;
    }

    String str_clone(String src) {
        String clone; 
        clone.data = NewAlloc(src.len+1, __LINE__);
        clone.len = src.len;
        for (int i = 0; i < src.len; i++) {
            clone.data[i] = src.data[i];
        }
        clone.data[src.len] = '\0';
        return clone;
    }

    String str_join(String array[], int n, String sep) {
        String new_string; 
        new_string.data = NULL;
        new_string.len = 0;
        int pivot =0 ;
        if  ( n <= 0) {
            if (alloc_fn == NULL) {
                if (!mem_error_flag) { mem_error_flag = 1; mem_error_in_line = __LINE__; }
                return new_string;
            }
            new_string.data = NewAlloc(1, __LINE__);
            if (new_string.data) { new_string.data[0] = '\0'; }
            return new_string;
        }

        for (int i = 0; i < n; i++) {
       
            int new_size = new_string.len + array[i].len;
            if (i < n - 1) {
                new_size += sep.len;
            }

            char* new_data = NewAlloc(new_size + 1, __LINE__);
            if (new_data == NULL) {
                if (!mem_error_flag) { mem_error_flag = 1; mem_error_in_line = __LINE__; }
                return new_string; 
            }
            for (int k = 0; k < pivot; k++) {
                new_data[k] = new_string.data[k];
            }
            if (new_string.data != NULL) {
                NewFree(new_string.data);
            }
            new_string.data = new_data;
            for (int inside = 0; inside < array[i].len; inside++) {
                new_string.data[pivot] = array[i].data[inside];
                pivot++;
            }
            if (i < n-1 ) {
                for (int inside = 0; inside < sep.len; inside++) {
                    new_string.data[pivot] = sep.data[inside];
                    pivot++;
                }
            }
            new_string.len = pivot;
            new_string.data[pivot] = '\0';
        }
        return new_string;
    }

    void str_destroy(String* src) {
        if (src == NULL) { return; }  
        if (src->data != NULL) {
            NewFree(src->data);   
            src->data = NULL;
        }
        src->len = 0;
    }

    String str_wrap(char* cstring) {
        String new_string; 
        new_string.data = cstring;
        new_string.len = LenCount(cstring);
        return new_string;
    }

    String* str_split(String src, String sep, int* n)
    {
        String* returner = NULL;

        if (sep.len <= 0) return NULL;

        String new_string;
        new_string.data = src.data;
        new_string.len = src.len;

        int checker = 0;
        int size_of_array = 1;

        for (int i = 0; i <= new_string.len - sep.len; i++) {
            checker = 1;
            for (int pivot = 0; pivot < sep.len; pivot++) {
                if (new_string.data[i + pivot] != sep.data[pivot]) {
                    checker = 0;
                    break;
                }
            }

            if (checker) {
                size_of_array++;
                i += sep.len - 1;
            }
        }

        String* string_list = NewAlloc(size_of_array * (int)sizeof(String), __LINE__);
        if (string_list == NULL) return NULL;

        String string_element;
        int counter = 0;
        int start = 0;
        for (int i = 0; i <= new_string.len - sep.len; i++) {
            checker = 1;
            for (int pivot = 0; pivot < sep.len; pivot++) {
                if (new_string.data[i + pivot] != sep.data[pivot]) {
                    checker = 0;
                    break;
                }
            }

            if (checker) {
                string_element.data = new_string.data + start;
                string_element.len = i - start;

                string_list[counter] = string_element;
                counter++;

                start = i + sep.len;
                i += sep.len - 1;
            }
        }

        string_element.data = new_string.data + start;
        string_element.len = new_string.len - start;
        string_list[counter] = string_element;
        counter++;

        *n = counter;
        returner = string_list;
        return returner;
    }

    String str_trim(String src, String cutset)
    {
        String result;
        result.data = src.data;
        result.len = src.len;

        int checker = 0;
        int start = 0;
        int end = src.len - 1;

        while (start < src.len) {
            checker = 0;
            for (int i = 0; i < cutset.len; i++) {
                if (src.data[start] == cutset.data[i]) {
                    checker = 1;
                    break;
                }
            }
            if (!checker) break;
            start++;
        }

        while (end >= start) {
            checker = 0;
            for (int i = 0; i < cutset.len; i++) {
                if (src.data[end] == cutset.data[i]) {
                    checker = 1;
                    break;
                }
            }
            if (!checker) break;
            end--;
        }

        result.data = src.data + start;
        result.len = end - start + 1;

        if (result.len < 0) result.len = 0;

        return result;
    }

    /* ----- STRING ITERATOR -----*/

    void str_println(String string) {
        for (int i = 0; i < string.len; i++) {
            printf("%c", string.data[i]);
        }
        printf("\n");
    }

    String_Iterator si_create(String src, String delimiter) {
        String_Iterator iterator;
        iterator.data = NULL; iterator.delimiter = NULL; iterator.len = 0; iterator.pivot = 0;
        if (delimiter.len == 0) { return iterator; }
    
        iterator.data = src.data;
        iterator.delimiter = delimiter.data;
        iterator.len = src.len;
        iterator.pivot = 0;
        return iterator;
    }

    int si_next(String_Iterator* s, String* slice)
    {
        int pivot_start = s->pivot;
        int delimiter_pivot = 0;
        int pivot_end = 0;
        if (s->pivot >= s->len) {
            return 0;
        }
        int delimiter_len = LenCount(s->delimiter);
        int data_len = s->len;
        int check = 0;
        for (int i = pivot_start; i <= data_len - delimiter_len; i++) {
            if (s->data[i] == s->delimiter[delimiter_pivot]) {
                delimiter_pivot++;
            }
            else {
                delimiter_pivot = 0;
            }
            if (delimiter_pivot == delimiter_len) {
                pivot_end = i - delimiter_len + 1;
                check = 1;
                break;
            }
        }
        if (check) {
            slice->data = s->data + pivot_start;
            slice->len = pivot_end - pivot_start;
            s->pivot = pivot_end + delimiter_len;
        }
        else {
            slice->data = s->data + pivot_start;
            slice->len = data_len - pivot_start;
            s->pivot = data_len;
        }
        return 1;
    }

    void si_restart(String_Iterator* s) {
        s->pivot = 0;
    }

