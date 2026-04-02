section     .text
    extern isr_handler
    extern irq_handler
    global idt_set_location

    idt_set_location:
        MOV eax, [esp + 4]
        LIDT [eax]
        RET

    ; in order to implement isr0 to isr13, we define those two following macros
    ; (two beacause there's two kinds of interrupt service routines : one with
    ; Error code associated, another one without):
    %macro ISR_NOERRCODE 1 ; The "1" indicate there is 1 argument provided
        global isr%1 ; Use of the macro ISR_NOERRCODE to declare functions isr0 to isr7, isr 9, isr15 to isr31 (%1 represents the associated "char" to the macro)
        isr%1: ; Execution of the corresponding function isr%1 when called in case of interrupt
            CLI ; Disable interrupts
            PUSH LONG 0 ; PUSH a false error code 
            PUSH LONG %1 ; PUSH the number of the interrupt
            JMP isr_common_stub
    %endmacro

    %macro ISR_ERRCODE 1
        global isr%1 ; Use of the macro ISR_ERRCODE to declare functions isr 8 and isr10 to isr14
        isr%1: ; Execution of the corresponding function isr%1 when called in case of interrupt
            ; No PUSH of a false number of error code, because this interrupt has one, that was already push by the processor
            CLI
            PUSH LONG %1
            JMP isr_common_stub
    %endmacro

    ISR_NOERRCODE 0
    ISR_NOERRCODE 1
    ISR_NOERRCODE 2
    ISR_NOERRCODE 3
    ISR_NOERRCODE 4
    ISR_NOERRCODE 5
    ISR_NOERRCODE 6
    ISR_NOERRCODE 7
    ISR_ERRCODE 8
    ISR_NOERRCODE 9
    ISR_ERRCODE 10
    ISR_ERRCODE 11
    ISR_ERRCODE 12
    ISR_ERRCODE 13
    ISR_ERRCODE 14
    ISR_NOERRCODE 15
    ISR_NOERRCODE 16
    ISR_NOERRCODE 17
    ISR_NOERRCODE 18
    ISR_NOERRCODE 19
    ISR_NOERRCODE 20
    ISR_NOERRCODE 21
    ISR_NOERRCODE 22
    ISR_NOERRCODE 23
    ISR_NOERRCODE 24
    ISR_NOERRCODE 25
    ISR_NOERRCODE 26
    ISR_NOERRCODE 27
    ISR_NOERRCODE 28
    ISR_NOERRCODE 29
    ISR_NOERRCODE 30
    ISR_NOERRCODE 31
    ISR_NOERRCODE 128
    ISR_NOERRCODE 177

    isr_common_stub:
        ; Interface to save the stack :
        ; => Step 1 : Saving all registers on the stack
        PUSHA ; Push in that order the general register on the stack : eax, ecx, edx, ebx, esp, ebp, esi, edi
        MOV eax, ds
        PUSH eax ; Push ds on the stack
        MOV eax, cr2
        PUSH eax ; Push cr2 (register that contains the virtual address which caused a Page fault exception (Exception CPU 0x0E)) on the stack
        ; Interface to clean registers :
        ; => Restore segments registers to the initial value of the Kernel Data segment to prepare the systemm to execute kernel code :
        MOV ax, 0x10
        MOV ds, ax
        MOV es, ax
        MOV fs, ax
        MOV gs, ax
        PUSH esp ; Push the adress of the stack into it => Will give the adress (pointer) of the struct that the C function isr_handler receive in parameter
        CALL isr_handler
        ADD esp, 8 ; We don't POP esp, because we don't want to restore the previous value, just to reajust the top of the stack to before Push the value of cr2 into it

        ; Interface to save the stack :
        ; => Step 2 : Restoring all registers on their previous values
        ; Restore the segment registers to the previous value of ds (convention: all the segment register point to the same memmory space: the data segment one)
        POP ebx ; Stock the previous value of ds into ebx
        MOV ds, bx
        MOV es, bx
        MOV fs, bx
        MOV gs, bx
        POPA ; Restore the general register
        ADD esp, 8
        STI
        IRET

    %macro IRQ 2 ; Two arguments provided => %1 will be the first one and %2 the second one 
        global irq%1
        irq%1:
            CLI
            PUSH LONG 0
            PUSH LONG %2
            JMP irq_common_stub
    %endmacro

    IRQ 0, 32
    IRQ 1, 33
    IRQ 2, 34
    IRQ 3, 35
    IRQ 4, 36
    IRQ 5, 37
    IRQ 6, 38
    IRQ 7, 39
    IRQ 8, 40
    IRQ 9, 41
    IRQ 10, 42
    IRQ 11, 43
    IRQ 12, 44
    IRQ 13, 45
    IRQ 14, 46
    IRQ 15, 47

    irq_common_stub:
        ; Interface to save the stack :
        ; => Step 1 : Saving all registers on the stack
        PUSHA ; Push in that order the general register on the stack : eax, ecx, edx, ebx, esp, ebp, esi, edi
        MOV eax, ds
        PUSH eax ; Push ds on the stack
        MOV eax, cr2
        PUSH eax ; Push cr2 (register that contains the virtual address which caused a Page fault exception (Exception CPU 0x0E)) on the stack
        ; Interface to clean registers :
        ; => Restore segments registers to the initial value of the Kernel Data segment to prepare the systemm to execute kernel code :
        MOV ax, 0x10
        MOV ds, ax
        MOV es, ax
        MOV fs, ax
        MOV gs, ax
        PUSH esp ; Push the adress of the stack into it => Will give the adress (pointer) of the struct that the C function isr_handler receive in parameter
        CALL irq_handler
        ADD esp, 8 ; We don't POP esp, because we don't want to restore the previous value, just to reajust the top of the stack to before Push the value of cr2 into it

        ; Interface to save the stack :
        ; => Step 2 : Restoring all registers on their previous values
        ; Restore the segment registers to the previous value of ds (convention: all the segment register point to the same memmory space: the data segment one)
        POP ebx ; Stock the previous value of ds into ebx
        MOV ds, bx
        MOV es, bx
        MOV fs, bx
        MOV gs, bx
        POPA ; Restore the general register
        ADD esp, 8
        STI
        IRET

section .note.GNU-stack noalloc noexec nowrite progbits
