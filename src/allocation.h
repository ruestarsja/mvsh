void append_char_to_str(char c, char** string_ref, int* string_size_ref, int* alloc_size_ref);
void append_str_to_arr(char* s, char*** array_ref, int* array_size_ref, int* alloc_size_ref);
void grow_str_alloc(char** string_ref, int* alloc_size_ref);
void grow_arr_alloc(char*** array_ref, int* alloc_size_ref);
void reset_str_alloc(int new_alloc_size, char** string_ref, int* string_size_ref, int* alloc_size_ref);
