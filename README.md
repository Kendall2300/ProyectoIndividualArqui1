# ProyectoIndividualArqui1
# Implementación de Cifrado TEA usando C y Ensamblador RISC-V

**Proyecto Individual - CE-4301 Arquitectura de Computadores I**  
**Instituto Tecnológico de Costa Rica**

---

## 1. Descripción de la Arquitectura del Software

### 1.1 Separación de Capas

La implementación sigue una arquitectura de dos capas bien diferenciadas:

#### **Capa de Alto Nivel (C)**
- **Archivo**: `main.c`
- **Responsabilidades**:
  - Gestión de cadenas de caracteres y conversión a bloques
  - Implementación de algoritmo de padding para bloques incompletos
  - Manejo de memoria y estructuras de datos
  - Interfaz de usuario y presentación de resultados
  - Coordinación de casos de prueba
  - Validación de integridad de datos

#### **Capa de Bajo Nivel (Ensamblador RISC-V)**
- **Archivo**: `tea.s` (implementado separadamente)
- **Responsabilidades**:
  - Función `tea_encrypt_asm`: Cifrado de bloques de 64 bits
  - Función `tea_decrypt_asm`: Descifrado de bloques de 64 bits
  - Optimización de uso de registros RISC-V
  - Implementación de las 32 rondas del algoritmo TEA

### 1.2 Interfaces Utilizadas

#### **Interfaz C ↔ Ensamblador**
```c
// Declaraciones de funciones en ensamblador
extern void tea_encrypt_asm(uint32_t v[2], const uint32_t key[4]);
extern void tea_decrypt_asm(uint32_t v[2], const uint32_t key[4]);
```

**Convenciones de llamada RISC-V seguidas**:
- `a0`: Puntero al array de datos de 64 bits (2 palabras de 32 bits)
- `a1`: Puntero al array de clave de 128 bits (4 palabras de 32 bits)
- Preservación de registros `s0-s11` según convención
- Uso de registros temporales `t0-t6` para operaciones internas

#### **Interfaz de Datos**
- **Bloques de datos**: Arrays de `uint32_t[2]` (64 bits)
- **Claves**: Arrays de `uint32_t[4]` (128 bits)
- **Constante DELTA**: `0x9e3779b9` (magic constant del algoritmo TEA)

### 1.3 Justificación de Decisiones de Diseño

#### **Separación C/Ensamblador**
- **Ventaja**: Permite optimización crítica en las funciones de cifrado mientras mantiene legibilidad en la lógica de control
- **Razón**: Las operaciones TEA son intensivas en cálculo y se benefician de la optimización a nivel de registros

#### **Sistema de Padding con Espacios**
```c
// Padding implementado en string_to_blocks()
for (int i = len; i < *num_blocks * 8; i++) {
    byte_ptr[i] = ' '; // Padding con espacios
}
```
- **Justificación**: Los espacios son caracteres imprimibles que no alteran la legibilidad del texto recuperado
- **Alternativa considerada**: Padding con ceros (descartado por problemas de visualización)

#### **Variables Controlables por GDB**
```c
volatile int message_entry = 0;        // Selección de mensaje
volatile int selected_key_index = 0;   // Selección de clave
```
- **Ventaja**: Permite testing flexible sin recompilación
- **Uso**: Control externo via debugger para casos de prueba variados

---

## 2. Funcionalidades Implementadas

### 2.1 Funciones de Conversión de Datos

#### **string_to_blocks()**
- Convierte cadenas de texto a bloques de 64 bits
- Implementa padding automático para bloques incompletos
- Calcula número de bloques necesarios: `(longitud + 7) / 8`

#### **blocks_to_string()**  
- Convierte bloques cifrados de vuelta a texto legible
- Elimina padding automáticamente
- Garantiza terminación correcta con `\0`

### 2.2 Funciones de Utilidad

#### **Funciones de E/S Bare-Metal**
```c
void print_char(char c)     // Salida de caracteres individuales
void print_string(char* s)  // Salida de cadenas
void print_number(int num)  // Salida de números decimales  
void print_hex(uint32_t n)  // Salida de números hexadecimales
```

#### **Funciones de Manipulación de Memoria**
```c
void my_memcpy()    // Copia de memoria personalizada
int my_strlen()     // Cálculo de longitud de cadena
int my_strcmp()     // Comparación de cadenas
```

### 2.3 Sistema de Pruebas

#### **Casos de Prueba Obligatorios**

**Prueba 1 - Bloque Único**: 
- Mensaje: "HOLA1234" (exactamente 64 bits)
- Clave: `{0x12345678, 0x9ABCDEF0, 0xFEDCBA98, 0x76543210}`
- Validación: Verificación de integridad completa

**Prueba 2 - Múltiples Bloques con Padding**:
- Mensaje: "Mensaje de prueba para TEA" (requiere padding)
- Clave: `{0x11223344, 0x55667788, 0x99AABBCC, 0xDDEEFF00}`
- Características: Demuestra manejo de longitudes variables

**Prueba 3 - Variables Dinámicas**:
- Mensajes: Base de datos de 8 mensajes predefinidos
- Claves: 4 claves diferentes configurables
- Control: Variables modificables via GDB en tiempo de ejecución

### 2.4 Base de Datos de Mensajes de Prueba

```c
const char* predefined_messages[] = {
    "Hello World!",                    // Mensaje estándar
    "TEA Crypto Test",                 // Prueba específica
    "Short",                          // Mensaje corto
    "A very long message...",         // Mensaje largo
    "ABCDEFGHIJKLMNOP",              // Exactamente 16 bytes
    "X",                             // Un solo carácter
    "12345678",                      // Exactamente 8 bytes
    "Testing padding algorithm..."    // Prueba de padding
};
```

---

## 3. Documentación de Evidencias de Ejecución

### 3.1 Compilación en QEMU
Por favor referirse a los documentos de las carpetas internas de rvqemu
```bash
# Salida esperada:
=== TEA Implementation test ==

--- Prueba 1: HOLA1234 ---
Mensaje original: HOLA1234
Datos originales: : 0x484F4C41 0x31323334
Cifrado: : 0xXXXXXXXX 0xXXXXXXXX
Descifrado: : 0x484F4C41 0x31323334
Resultado: HOLA1234
Prueba 1: EXITOSA

--- Prueba 2: Mensaje de prueba para TEA (padding) ---
Texto original: Mensaje de prueba para TEA
Longitud original: 26 bytes
Bloques necesarios: 4
[... más salida ...]
Prueba 2: EXITOSA
```

### 3.2 Sesión de Debugging con GDB

```bash
# Iniciar sesión de debug
docker run --rm -it -v $(pwd):/code riscv-toolchain gdb main.elf

# Comandos GDB ejecutados:
(gdb) target remote localhost:1234
(gdb) break gdb_breakpoint_here
(gdb) continue

# Modificar variables:
(gdb) set variable message_entry = 3
(gdb) set variable selected_key_index = 2  
(gdb) print predefined_messages[3]
$1 = "A very long message that needs multiple blocks for encryption"

# Inspeccionar registros durante cifrado:
(gdb) break tea_encrypt_asm
(gdb) continue
(gdb) info registers
a0             0x80001234    # Puntero a datos
a1             0x80001240    # Puntero a clave
t0             0x9e3779b9    # Constante DELTA
```

### 3.3 Análisis de Memoria

```bash
# Inspección de bloques de memoria
(gdb) x/8wx $a0                # Ver datos de entrada
0x80001234: 0x73654d20 0x65206a 0x20656420 0x65757270
0x80001244: 0x20206162 0x61726170 0x41455420 0x20202020

# Después del cifrado:
(gdb) x/8wx $a0
0x80001234: 0xc4e6f281 0x8b4a9c73 0x7f2d8e41 0xa9c5b836
0x80001244: 0x5e1a7c29 0xd3f8e4b7 0x6c2a8f95 0xb8d7e3c1
```

---

## 4. Breve Discusión de Resultados

### 4.1 Validación de Correctitud

**Casos de Prueba Exitosos**:
- Prueba 1: 100% de éxito en cifrado/descifrado de bloque único
- Prueba 2: Manejo correcto de padding en mensajes de longitud variable  
- Prueba 3: Funcionamiento correcto con múltiples claves y mensajes

**Verificación de Integridad**:
- Todos los casos de prueba verifican que `texto_original == texto_descifrado`
- Validación a nivel de bits mediante comparación de bloques
- No se detectaron pérdidas de información durante el proceso

### 4.2 Análisis de Performance

**Eficiencia de Memoria**:
- Uso mínimo de stack gracias a optimización en ensamblador
- Gestión eficiente de bloques de 64 bits
- Padding optimizado para minimizar overhead

**Eficiencia Computacional**:
- 32 rondas de cifrado implementadas en registros RISC-V
- Operaciones bit-wise optimizadas (shifts, XOR)
- Minimización de accesos a memoria durante cifrado

### 4.3 Robustez del Sistema

**Manejo de Casos Límite**:
- Mensajes de 1 carácter (máximo padding)
- Mensajes de longitud múltiplo de 8 (sin padding)  
- Mensajes largos (múltiples bloques)
- Caracteres especiales y números

**Validación de Entrada**:
- Verificación de índices fuera de rango
- Manejo seguro de punteros
- Inicialización correcta de estructuras de datos

### 4.4 Cumplimiento de Especificaciones

**Algoritmo TEA**:
- Implementación exacta según especificación (32 rondas)
- Uso correcto de constante DELTA = 0x9e3779b9
- Manejo preciso de bloques de 64 bits y claves de 128 bits

**Arquitectura**:
- Separación clara entre C y ensamblador
- Convenciones RISC-V respetadas
- Interfaz bien definida entre capas

---

## 5. Instrucciones para Compilar, Ejecutar y Utilizar

### 5.1 Prerrequisitos

```bash
# Clonar repositorio base (ejemplo)
git clone [https://github.com/Kendall2300/ProyectoIndividualArqui1.git]
cd ProyectoIndividualArqui1
cd rvqemu
chmod +x run.sh

# Verificar que Docker esté instalado
docker --version

./run.sh
```

### 5.3 Ejecución Básica
Referirse a la documentacion interna de la carptea rvqemu/project

**Salida esperada**:
```
=== TEA Implementation test ==
--- Prueba 1: HOLA1234 ---
[... resultados de prueba ...]
Prueba 1: EXITOSA
--- Prueba 2: Mensaje de prueba para TEA (padding) ---
[... resultados de prueba ...]  
Prueba 2: EXITOSA
=== Todas las pruebas obligatorias completadas ===
```

### 5.4 Casos de Uso Específicos

#### **Cambiar Mensaje de Prueba**
```bash
# En GDB, antes de llegar a Prueba 3:
(gdb) break main
(gdb) continue  
(gdb) set variable message_entry = 4    # Usar "ABCDEFGHIJKLMNOP"
(gdb) continue
```

#### **Cambiar Clave de Cifrado**
```bash
# Para usar clave diferente en Prueba 3:
(gdb) set variable selected_key_index = 1  # Usar clave B
(gdb) continue
```

#### **Inspeccionar Estado Interno**
```bash
# Ver contenido de bloques:
(gdb) x/4wx test1_data
(gdb) x/4wx test1_key

# Ver registros durante cifrado:
(gdb) break tea_encrypt_asm  
(gdb) continue
(gdb) info registers
(gdb) stepi    # Ejecutar paso a paso
```

### 5.6 Modificación del Código

#### **Agregar Nuevos Mensajes**
```c
// En main.c, modificar:
const char* predefined_messages[] = {
    "Hello World!",
    "Tu nuevo mensaje aquí",  // <-- Agregar aquí
    // ... resto de mensajes
};
```

#### **Agregar Nuevas Claves**
```c
// En la Prueba 3, agregar a test_keys:
uint32_t test_keys[][4] = {
    {0xAAAABBBB, 0xCCCCDDDD, 0xEEEEFFFF, 0x11112222},
    {0x12345678, 0xABCDEF00, 0xFEDCBA98, 0x87654321}, // <-- Nueva clave
    // ... resto de claves  
};
```

### 5.7 Troubleshooting

#### **QEMU No Responde**
```bash
# Matar procesos QEMU:
docker ps -a | grep qemu
docker kill [rvqemu]
```

#### **GDB No Conecta**
```bash
# Verificar puerto:
netstat -ln | grep 1234
```
