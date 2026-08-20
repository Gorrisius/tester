#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>

#include "strings.h"

#include "test.h"

#include <assert.h>



void run_tests() {
    set_allocation_functions(malloc, free);
    test_1(); printf("/n");
    test_2(); printf("/n");
    test_3(); printf("/n");
    test_4(); printf("/n");
    test_5(); printf("/n");
    test_6(); printf("/n");
    test_7(); printf("/n");
    test_8(); printf("/n");
    test_9(); printf("/n");
    test_10(); printf("/n");
    test_11(); printf("/n");
}

int string_eq_cstring(String s, const char* cstr)
{
    if (cstr == NULL) return 0;

    int i = 0;
    while (i < s.len && cstr[i] != '\0') {
        if (s.data[i] != cstr[i]) return 0;
        i++;
    }

    return (i == s.len && cstr[i] == '\0');
}

int string_eq_checker(char* string0, char* string) {
    if (LenCount(string0) == 0 || LenCount(string0) != LenCount(string) || LenCount(string) == 0) {
        return 0;
    }
    for (int i = 0; i < LenCount(string0); i++) {
        if (string0[i] != string[i]) {
            return 0;
        }
    }
    return 1;
}
// String_Builder
void test_1() {

    String_Builder sb;
    sb_init(&sb);

    String new_string = str_wrap("hi");
    new_string.len = 2;

    sb_printf(&sb, "#i #f #s\ndalsi radek\ndalsi\ttradek\n#S#c", 10, 3.2, "ahoj svete",new_string,'!');
    String first = sb_clone_to_string(sb);

    assert(string_eq_cstring(first, "10 3.200000 ahoj svete\ndalsi radek\ndalsi\ttradek\nhi!"));
    
    sb_clear(&sb);

    sb_printf(&sb, "predtim bylo #S", first);
    String second = sb_clone_to_string(sb);

    assert(string_eq_cstring(second, "predtim bylo 10 3.200000 ahoj svete\ndalsi radek\ndalsi\ttradek\nhi!"));

    sb_destroy(&sb);
    str_print(second);

    String string_builder_string = str_wrap("This is String converted into String_Builder and back");
    String_Builder new_string_builder = sb_from_string(string_builder_string);
    String string_builder_text = sb_clone_to_string(new_string_builder);
    str_println(string_builder_text);
    assert(string_eq_cstring(string_builder_text, "This is String converted into String_Builder and back"));
   
    str_destroy(&first);
    str_destroy(&second);
    
    sb_destroy(&new_string_builder);
    str_destroy(&string_builder_text);
    
}

void test_2() {
    String new_string = str_clone_from_cstring("I was string onec, now I'm the String");
    str_println(new_string);
    assert(string_eq_cstring(new_string, "I was string onec, now I'm the String"));
    char* string = str_clone_to_cstring(&new_string);
    assert(string_eq_checker(string, "I was string onec, now I'm the String"));
    printf("%s\n",string);

    String first_string = str_clone(new_string);
    String_Builder first_builder;
    sb_init(&first_builder);
    sb_printf(&first_builder, "This one is copy of << #S >>", first_string);
    String printer1 = sb_clone_to_string(first_builder);
    str_print(printer1);
    printf("\n" );


    sb_destroy(&first_builder);
    assert(first_builder.data == NULL);
    str_destroy(&new_string);
    NewFree(string);
    str_destroy(&first_string);
    str_destroy(&printer1);
    
}
// Join
void test_3() {
    String arr[3];
    arr[0] = str_wrap("A");
    arr[1] = str_wrap("B");
    arr[2] = str_wrap("C");
    String sep = str_wrap(",");
    String joined = str_join(arr, 3, sep);
    assert(string_eq_cstring(joined, "A,B,C"));
    str_print(joined);
    str_destroy(&joined);
}
// Split
void test_4() {
    String text = str_wrap("IMAT,UPS,JCS,JP");
    assert(string_eq_cstring(text, "IMAT,UPS,JCS,JP"));

    String sep = str_wrap(",");
    assert(string_eq_cstring(sep, ","));

    int count = 0;
    String* parts = str_split(text, sep, &count);

    assert(string_eq_cstring(parts[0], "IMAT"));
    assert(string_eq_cstring(parts[1], "UPS"));
    assert(string_eq_cstring(parts[2], "JCS"));
    assert(string_eq_cstring(parts[3], "JP"));

    printf("Split found %d parts:\n", count);
    for (int i = 0; i < count; i++) {
        str_println(parts[i]); 
    }
    NewFree(parts);
}
// Trim 
void test_5() {

        String text = str_wrap("   ---Hello World---   ");
        assert(text.data!= NULL);

        String cutset = str_wrap(" -"); 
        assert(cutset.data != NULL);

        String trimmed = str_trim(text, cutset);
        assert(string_eq_cstring(trimmed, "Hello World"));

        printf("Original:  ");
        str_println(text);
        printf("Trimmed:  ");
        str_println(trimmed);
}
// Iterator
void test_6() {
    String foo = str_clone_from_cstring("resim-*-domaci-*-ulohu");
    String delim = str_clone_from_cstring("-*-");

    String_Iterator tester_iterator  = si_create(foo, delim);
    String tester;
    
    si_next(&tester_iterator, &tester);
    assert(string_eq_cstring(tester, "resim"));
    si_next(&tester_iterator, &tester);
    assert(string_eq_cstring(tester, "domaci"));
    si_next(&tester_iterator, &tester);
    assert(string_eq_cstring(tester, "ulohu"));

    String_Iterator si = si_create(foo, delim);
    String s;
    while (si_next(&si, &s))
    {
        str_println(s);
    }
    str_destroy(&foo); 
    str_destroy(&delim);
}
// Empty String Builder 
void test_7() {
    String string = str_wrap("");
    String_Builder sb = sb_from_string(string);
    String res = sb_clone_to_string(sb);
    assert(res.len == 0);
    if (res.len > 0) assert(string_eq_cstring(res, ""));
    sb_destroy(&sb);
    str_destroy(&res);
}
// Join
void test_8() {
    
    String empty_array[1];
    String sep = str_wrap(",");
    String joined = str_join(empty_array, 0, sep);
    assert(joined.len == 0);
    str_destroy(&joined);
}
// Stplit 
void test_9() {
    int count = 0;
    String sep = str_wrap(",");
    String string = str_wrap("A");
    String* parts = str_split(string, sep, &count);
    assert(count == 1);
    assert(string_eq_cstring(parts[0], "A"));
    NewFree(parts);

    String only_sep = str_wrap(",");
    parts = str_split(only_sep, sep, &count);
    assert(count == 2); 
    NewFree(parts);

    String no_sep = str_wrap("ABC");
    parts = str_split(no_sep, sep, &count);
    assert(count == 1);
    assert(string_eq_cstring(parts[0], "ABC"));
    NewFree(parts);
}
// Trim
void test_10() {
    String to_trim = str_wrap("...");
    String cut = str_wrap(".");
    String trimmed = str_trim(to_trim, cut);
    assert(trimmed.len == 0);
    String res = str_wrap("");
    trimmed = str_trim(res, cut);
    assert(trimmed.len == 0);

}
//Iterator
void test_11() {
    String string = str_wrap("");
    String sep = str_wrap(",");
    String_Iterator it = si_create(string, sep);
    String slice;
    int next = si_next(&it, &slice);
    assert(next == 0);

}



