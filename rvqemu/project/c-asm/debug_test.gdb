target remote :1234
set variable message_entry = N
set variable selected_key_index = N
break main
break tea_encrypt_asm
break tea_decrypt_asm
layout asm
layout regs
continue
step
step
info registers
continue
step
info registers
monitor quit
quit