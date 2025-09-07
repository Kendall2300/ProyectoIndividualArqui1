#asm_encrypt.s
#Kendall Martinez Carvajal
#kendallmc@estudiantec.cr
#2020027358

.text
.globl tea_encrypt_asm
.globl tea_decrypt_asm

# Constante DELTA
.equ DELTA, 0x9e3779b9

# tea_encrypt_asm(uint32_t v[2], const uint32_t key[4])
# a0: puntero a v[2]
# a1: puntero a key[4]
tea_encrypt_asm:
    # Preservar registros
    addi sp, sp, -32
    sw s0, 0(sp)
    sw s1, 4(sp) 
    sw s2, 8(sp)
    sw s3, 12(sp)
    sw s4, 16(sp)
    sw s5, 20(sp)
    sw s6, 24(sp)
    sw s7, 28(sp)
    
    # Cargar v[0], v[1]
    lw s0, 0(a0)        # s0 = v0
    lw s1, 4(a0)        # s1 = v1
    
    # Cargar key[0-3]
    lw s2, 0(a1)        # s2 = key[0]
    lw s3, 4(a1)        # s3 = key[1]
    lw s4, 8(a1)        # s4 = key[2]
    lw s5, 12(a1)       # s5 = key[3]
    
    # Inicializar
    li s6, 0            # s6 = sum = 0
    li s7, 32           # s7 = contador
    li t6, DELTA        # t6 = DELTA
    
encrypt_loop:
    beqz s7, encrypt_end
    
    # sum += DELTA
    add s6, s6, t6
    
    # v0 += ((v1 << 4) + key[0]) ^ (v1 + sum) ^ ((v1 >> 5) + key[1])
    slli t0, s1, 4      # t0 = v1 << 4
    add t0, t0, s2      # t0 = (v1 << 4) + key[0]
    add t1, s1, s6      # t1 = v1 + sum
    srli t2, s1, 5      # t2 = v1 >> 5
    add t2, t2, s3      # t2 = (v1 >> 5) + key[1]
    xor t0, t0, t1      # t0 ^= (v1 + sum)
    xor t0, t0, t2      # t0 ^= ((v1 >> 5) + key[1])
    add s0, s0, t0      # v0 += resultado
    
    # v1 += ((v0 << 4) + key[2]) ^ (v0 + sum) ^ ((v0 >> 5) + key[3])
    slli t0, s0, 4      # t0 = v0 << 4
    add t0, t0, s4      # t0 = (v0 << 4) + key[2]
    add t1, s0, s6      # t1 = v0 + sum
    srli t2, s0, 5      # t2 = v0 >> 5
    add t2, t2, s5      # t2 = (v0 >> 5) + key[3]
    xor t0, t0, t1      # t0 ^= (v0 + sum)
    xor t0, t0, t2      # t0 ^= ((v0 >> 5) + key[3])
    add s1, s1, t0      # v1 += resultado
    
    addi s7, s7, -1     # contador--
    j encrypt_loop
    
encrypt_end:
    # Guardar resultados
    sw s0, 0(a0)        # v[0] = s0
    sw s1, 4(a0)        # v[1] = s1
    
    # Restaurar registros
    lw s0, 0(sp)
    lw s1, 4(sp)
    lw s2, 8(sp)
    lw s3, 12(sp)
    lw s4, 16(sp)
    lw s5, 20(sp)
    lw s6, 24(sp)
    lw s7, 28(sp)
    addi sp, sp, 32
    
    ret


# tea_decrypt_asm(uint32_t v[2], const uint32_t key[4])
# a0: puntero a v[2]
# a1: puntero a key[4]
tea_decrypt_asm:
    # Preservar registros
    addi sp, sp, -32
    sw s0, 0(sp)
    sw s1, 4(sp)
    sw s2, 8(sp)
    sw s3, 12(sp)
    sw s4, 16(sp)
    sw s5, 20(sp)
    sw s6, 24(sp)
    sw s7, 28(sp)
    
    # Cargar v[0], v[1]
    lw s0, 0(a0)        # s0 = v0
    lw s1, 4(a0)        # s1 = v1
    
    # Cargar key[0-3]
    lw s2, 0(a1)        # s2 = key[0]
    lw s3, 4(a1)        # s3 = key[1]
    lw s4, 8(a1)        # s4 = key[2]
    lw s5, 12(a1)       # s5 = key[3]
    
    # Inicializar para descifrado
    li t6, DELTA        # t6 = DELTA
    li s6, 32
    mul s6, s6, t6      # s6 = sum = DELTA * 32
    li s7, 32           # s7 = contador
    
decrypt_loop:
    beqz s7, decrypt_end
    
    # v1 -= ((v0 << 4) + key[2]) ^ (v0 + sum) ^ ((v0 >> 5) + key[3])
    slli t0, s0, 4      # t0 = v0 << 4
    add t0, t0, s4      # t0 = (v0 << 4) + key[2]
    add t1, s0, s6      # t1 = v0 + sum
    srli t2, s0, 5      # t2 = v0 >> 5
    add t2, t2, s5      # t2 = (v0 >> 5) + key[3]
    xor t0, t0, t1      # t0 ^= (v0 + sum)
    xor t0, t0, t2      # t0 ^= ((v0 >> 5) + key[3])
    sub s1, s1, t0      # v1 -= resultado
    
    # v0 -= ((v1 << 4) + key[0]) ^ (v1 + sum) ^ ((v1 >> 5) + key[1])
    slli t0, s1, 4      # t0 = v1 << 4
    add t0, t0, s2      # t0 = (v1 << 4) + key[0]
    add t1, s1, s6      # t1 = v1 + sum
    srli t2, s1, 5      # t2 = v1 >> 5
    add t2, t2, s3      # t2 = (v1 >> 5) + key[1]
    xor t0, t0, t1      # t0 ^= (v1 + sum)
    xor t0, t0, t2      # t0 ^= ((v1 >> 5) + key[1])
    sub s0, s0, t0      # v0 -= resultado
    
    # sum -= DELTA
    sub s6, s6, t6
    
    addi s7, s7, -1     # contador--
    j decrypt_loop
    
decrypt_end:
    # Guardar resultados
    sw s0, 0(a0)        # v[0] = s0
    sw s1, 4(a0)        # v[1] = s1
    
    # Restaurar registros
    lw s0, 0(sp)
    lw s1, 4(sp)
    lw s2, 8(sp)
    lw s3, 12(sp)
    lw s4, 16(sp)
    lw s5, 20(sp)
    lw s6, 24(sp)
    lw s7, 28(sp)
    addi sp, sp, 32
    
    ret
    