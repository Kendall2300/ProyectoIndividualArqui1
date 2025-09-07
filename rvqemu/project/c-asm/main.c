// Simple C program that calls TEA assembly functions
// This demonstrates C+assembly integration in RISC-V for TEA encryption

// Manual type definitions
typedef unsigned int uint32_t;
typedef signed int int32_t;
typedef unsigned char uint8_t;

// Assembly function declarations
extern void tea_encrypt_asm(uint32_t v[2], const uint32_t key[4]);
extern void tea_decrypt_asm(uint32_t v[2], const uint32_t key[4]);

// Forward declarations to avoid implicit declaration warnings
void print_char(char c);
void print_string(const char* str);
void print_number(int num);
void print_hex(uint32_t num);
void my_memcpy(void* dest, const void* src, int n);

// Database of predefined messages for testing
const char* predefined_messages[] = {
    "Hello World!",
    "TEA Crypto Test",
    "Short",
    "A very long message that needs multiple blocks for encryption",
    "ABCDEFGHIJKLMNOP",  // Exactly 16 bytes
    "X",                  // Single character
    "12345678",          // Exactly 8 bytes
    "Testing padding algorithm with various lengths"
};

uint32_t test_keys[][4] = {
        {0xAAAABBBB, 0xCCCCDDDD, 0xEEEEFFFF, 0x11112222}, // Clave A
        {0x33334444, 0x55556666, 0x77778888, 0x9999AAAA}, // Clave B  
        {0xBBBBCCCC, 0xDDDDEEEE, 0xFFFF0000, 0x11112222}, // Clave C
        {0x12345678, 0x9ABCDEF0, 0xFEDCBA98, 0x76543210}  // Clave original
    };

const int num_predefined_messages = sizeof(predefined_messages) / sizeof(predefined_messages[0]);

// GDB controllable variable for message selection in test 3
volatile int message_entry = 0;  // Use: (gdb) set variable message_entry = N

// Simple implementation of basic functions since we're in bare-metal environment
void print_char(char c) {
    // In a real bare-metal environment, this would write to UART
    // This is just a placeholder
    volatile char *uart = (volatile char*)0x10000000;
    *uart = c;
}

//Simple implementation of a print in bare-metal enviroment
void print_string(const char* str) {
    while (*str) {
        print_char(*str++);
    }
}

//Simple implementation of a print in bare-metal enviroment
void print_number(int num) {
    if (num == 0) {
        print_char('0');
        return;
    }
    if (num < 0) {
        print_char('-');
        num = -num;
    }
    char buffer[10];
    int i = 0;
    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }
    // Print digits in reverse order
    while (i > 0) {
        print_char(buffer[--i]);
    }
}

//Simple implementation of a print in bare-metal enviroment
void print_hex(uint32_t num) {
    const char hex_chars[] = "0123456789ABCDEF";
    print_string("0x");
    for (int i = 7; i >= 0; i--) {
        print_char(hex_chars[(num >> (i * 4)) & 0xF]);
    }
}

// Simple string length calculation
int my_strlen(const char* str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

// Function to convert string to blocks with padding
void string_to_blocks(const char* str, uint32_t* blocks, int* num_blocks) {
    int len = my_strlen(str);
    *num_blocks = (len + 7) / 8; // Round up to multiple of 8
    
    // Initialize all blocks to zero
    for (int i = 0; i < *num_blocks * 2; i++) {
        blocks[i] = 0;
    }
    
    // Copy string data
    my_memcpy(blocks, str, len);
    
    // Apply padding with spaces if needed
    char* byte_ptr = (char*)blocks;
    for (int i = len; i < *num_blocks * 8; i++) {
        byte_ptr[i] = ' '; // Padding with spaces
    }
}

// Function to convert blocks back to string (removing padding)
void blocks_to_string(uint32_t* blocks, int num_blocks, char* output) {
    my_memcpy(output, blocks, num_blocks * 8);
    output[num_blocks * 8] = '\0';
    
    // Remove trailing spaces (padding)
    int len = my_strlen(output);
    while (len > 0 && output[len-1] == ' ') {
        output[--len] = '\0';
    }
}

// Simple memory copy function
void my_memcpy(void* dest, const void* src, int n) {
    char* d = (char*)dest;
    const char* s = (const char*)src;
    for (int i = 0; i < n; i++) {
        d[i] = s[i];
    }
}

// Simple string comparison
int my_strcmp(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] && s2[i] && s1[i] == s2[i]) i++;
    return s1[i] - s2[i];
}

void print_hex_data(const char* label, uint32_t data[2]) {
    print_string(label);
    print_string(": ");
    print_hex(data[0]);
    print_string(" ");
    print_hex(data[1]);
    print_string("\n");
}

void main() {
    print_string("=== TEA Implementation test ==\n");

    //Caso de prueba 1, solicitado en la indicacion: HOLA1234
    print_string("\n--- Prueba 1: HOLA1234 ---\n");

    uint32_t test1_data[2];
    my_memcpy(test1_data, "HOLA1234", 8);

    uint32_t test1_key[4] = {0x12345678, 0x9ABCDEF0, 0xFEDCBA98, 0x76543210};

    print_string("Mensaje original: HOLA1234\n");
    print_hex_data("Datos originales: ", test1_data);

    //Empezar el cifrado
    tea_encrypt_asm(test1_data, test1_key);
    print_hex_data("Cifrado: ", test1_data);

    //Descifrar
    tea_decrypt_asm(test1_data, test1_key);
    print_hex_data("Descifrado: ",test1_data);

    //Verificar resultado
    char result1[9];
    my_memcpy(result1, test1_data, 8);
    result1[8] = '\0';

    print_string("Resultado: ");
    print_string(result1);
    print_string("\n");

    if (my_strcmp(result1, "HOLA1234") == 0) {
        print_string("Prueba 1: EXITOSA\n");
    } else {
        print_string("Prueba 1: FALLO\n");
    }

    //Caso de prueba 2, solicitado en la especificacion, Cadena que requiere padding (como especifica el proyecto)
    print_string("\n--- Prueba 2: Mensaje de prueba para TEA (padding) ---\n");

    const char* test2_text = "Mensaje de prueba para TEA";
    uint32_t test2_key[4] = {0x11223344, 0x55667788, 0x99AABBCC, 0xDDEEFF00};
    
    print_string("Texto original: ");
    print_string(test2_text);
    print_string("\n");
    
    // Calcular número de bloques necesarios
    int test2_blocks_count;
    uint32_t test2_blocks[8]; // Suficiente espacio para el mensaje
    string_to_blocks(test2_text, test2_blocks, &test2_blocks_count);
    
    print_string("Longitud original: ");
    print_number(my_strlen(test2_text));
    print_string(" bytes\n");
    print_string("Bloques necesarios: ");
    print_number(test2_blocks_count);
    print_string("\n");
    
    // Mostrar bloques antes del cifrado
    print_string("Bloques con padding:\n");
    for (int i = 0; i < test2_blocks_count; i++) {
        print_string("Bloque ");
        print_number(i);
        print_string(": ");
        print_hex(test2_blocks[i*2]);
        print_string(" ");
        print_hex(test2_blocks[i*2 + 1]);
        print_string("\n");
    }
    
    // Cifrar todos los bloques
    print_string("\nCifrando bloques...\n");
    for (int i = 0; i < test2_blocks_count; i++) {
        tea_encrypt_asm(&test2_blocks[i*2], test2_key);
    }
    
    // Descifrar todos los bloques
    print_string("Descifrando bloques...\n");
    for (int i = 0; i < test2_blocks_count; i++) {
        tea_decrypt_asm(&test2_blocks[i*2], test2_key);
    }
    
    // Convertir de vuelta a string
    char test2_result[64];
    blocks_to_string(test2_blocks, test2_blocks_count, test2_result);
    
    print_string("Texto recuperado: ");
    print_string(test2_result);
    print_string("\n");
    
    if (my_strcmp(test2_result, test2_text) == 0) {
        print_string("Prueba 2: EXITOSA\n");
    } else {
        print_string("Prueba 2: FALLO\n");
    }
    
    print_string("\n=== Todas las pruebas obligatorias completadas ===\n");

    //Prueba volatil

    // Caso de prueba 3: Demostración de claves y mensajes variables
    print_string("\n--- Prueba 3: Claves y Mensajes Variables ---\n");    
    
    const char* key_names[] = {"A", "B", "C", "Original"};
    const int num_test_keys = 4;
    
    // Variables controlables por GDB
    volatile int selected_key_index = 0;  // Índice de clave a usar
    
    print_string("Variables controlables por GDB:\n");
    print_string("  message_entry = ");
    print_number(message_entry);
    print_string(" (mensaje a usar, 0-");
    print_number(num_predefined_messages - 1);
    print_string(")\n");
    print_string("  selected_key_index = ");
    print_number(selected_key_index);
    print_string(" (clave a usar, 0-");
    print_number(num_test_keys - 1);
    print_string(")\n\n");
    
    // Validar índices
    if (message_entry < 0 || message_entry >= num_predefined_messages) {
        print_string("ADVERTENCIA: message_entry fuera de rango, usando 0\n");
        message_entry = 0;
    }
    if (selected_key_index < 0 || selected_key_index >= num_test_keys) {
        print_string("ADVERTENCIA: selected_key_index fuera de rango, usando 0\n");
        selected_key_index = 0;
    }
    
    // Mostrar selecciones actuales
    print_string("Mensaje seleccionado (");
    print_number(message_entry);
    print_string("): \"");
    print_string(predefined_messages[message_entry]);
    print_string("\"\n");
    
    print_string("Clave seleccionada (");
    print_number(selected_key_index);
    print_string(" - ");
    print_string(key_names[selected_key_index]);
    print_string("): ");
    for (int i = 0; i < 4; i++) {
        print_hex(test_keys[selected_key_index][i]);
        print_string(" ");
    }
    print_string("\n\n");
    
    // Procesar el mensaje seleccionado con la clave seleccionada
    const char* selected_text = predefined_messages[message_entry];
    uint32_t* selected_key = test_keys[selected_key_index];
    
    // Calcular bloques necesarios
    int test3_blocks_count;
    uint32_t test3_blocks[16]; // Espacio suficiente para mensajes largos
    string_to_blocks(selected_text, test3_blocks, &test3_blocks_count);
    
    // Hacer una copia para verificación posterior
    uint32_t original_blocks[16];
    for (int i = 0; i < test3_blocks_count * 2; i++) {
        original_blocks[i] = test3_blocks[i];
    }
    
    print_string("Procesando mensaje:\n");
    print_string("  Longitud: ");
    print_number(my_strlen(selected_text));
    print_string(" bytes\n");
    print_string("  Bloques requeridos: ");
    print_number(test3_blocks_count);
    print_string("\n");
    
    // Mostrar bloques originales
    print_string("\nBloques con padding:\n");
    for (int i = 0; i < test3_blocks_count; i++) {
        print_string("  Bloque ");
        print_number(i);
        print_string(": ");
        print_hex(test3_blocks[i*2]);
        print_string(" ");
        print_hex(test3_blocks[i*2 + 1]);
        print_string("\n");
    }
    
    // Cifrar todos los bloques
    print_string("\nCIFRANDO con clave ");
    print_string(key_names[selected_key_index]);
    print_string("...\n");
    for (int i = 0; i < test3_blocks_count; i++) {
        print_string("  Cifrando bloque ");
        print_number(i);
        print_string(": ");
        print_hex(test3_blocks[i*2]);
        print_string(" ");
        print_hex(test3_blocks[i*2 + 1]);
        
        tea_encrypt_asm(&test3_blocks[i*2], selected_key);
        
        print_string(" -> ");
        print_hex(test3_blocks[i*2]);
        print_string(" ");
        print_hex(test3_blocks[i*2 + 1]);
        print_string("\n");
    }
    
    // Descifrar todos los bloques
    print_string("\nDESCIFRANDO con clave ");
    print_string(key_names[selected_key_index]);
    print_string("...\n");
    for (int i = 0; i < test3_blocks_count; i++) {
        print_string("  Descifrando bloque ");
        print_number(i);
        print_string(": ");
        print_hex(test3_blocks[i*2]);
        print_string(" ");
        print_hex(test3_blocks[i*2 + 1]);
        
        tea_decrypt_asm(&test3_blocks[i*2], selected_key);
        
        print_string(" -> ");
        print_hex(test3_blocks[i*2]);
        print_string(" ");
        print_hex(test3_blocks[i*2 + 1]);
        print_string("\n");
    }
    
    // Verificar integridad
    print_string("\nVERIFICACION DE INTEGRIDAD:\n");
    int integrity_ok = 1;
    for (int i = 0; i < test3_blocks_count * 2; i++) {
        if (test3_blocks[i] != original_blocks[i]) {
            integrity_ok = 0;
            print_string("  ERROR: Diferencia en palabra ");
            print_number(i);
            print_string(": esperado ");
            print_hex(original_blocks[i]);
            print_string(", obtenido ");
            print_hex(test3_blocks[i]);
            print_string("\n");
        }
    }
    
    // Convertir de vuelta a string y verificar
    char test3_result[128];
    blocks_to_string(test3_blocks, test3_blocks_count, test3_result);
    
    print_string("\nRESULTADOS:\n");
    print_string("  Texto original:   \"");
    print_string(selected_text);
    print_string("\"\n");
    print_string("  Texto recuperado: \"");
    print_string(test3_result);
    print_string("\"\n");
    
    if (my_strcmp(test3_result, selected_text) == 0 && integrity_ok) {
        print_string("  Estado: EXITOSA\n");
    } else {
        print_string("  Estado: FALLO\n");
    }    
    print_string("\nPrueba 3: COMPLETADA\n");
    print_string("=====================================================\n");
}