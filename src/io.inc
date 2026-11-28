getStringLength:
        xor rax, rax
.loop:
        mov dl, [rcx+rax]
        cmp dl, 0
        je .end
        add rax, 1
        jmp .loop

.end:

        ret

read:
        sub rsp,72

        ;buffer
        mov qword[rsp+56], rcx

        ;handle
        mov ecx, -10
        call [GetStdHandle]
        mov qword[rsp+64], rax

        mov rcx, qword[rsp+64]
        mov rdx, qword[rsp+56]
        mov r8d, 64
        xor r9d, r9d
        mov qword[rsp+32], 0
        call [ReadFile]

        add rsp, 72
        ret

readInt:
        sub rsp,72

        ;buffer
        mov qword[rsp+56], rcx

        ;handle
        mov ecx, -10
        call [GetStdHandle]
        mov qword[rsp+64], rax

        .untilNum:
                ;read
                mov rcx, qword[rsp+64]
                mov rdx, qword[rsp+56]
                mov r8d, 64
                lea r9d, [bytesRead]
                mov qword[rsp+32], 0
                call [ReadFile]

                ;rdi is the inc for the input
                xor rdi, rdi
                mov qword[numBuff], 0
                .toNum:
                        ;check against all numbers using ascii values
                        mov dl, [input+rdi]

                                cmp dl, 48
                                jne .check1

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 0
                                mov [numBuff], rax

                                jmp .inc

                        .check1:

                                cmp dl, 49
                                jne .check2

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 1
                                mov [numBuff], rax

                                jmp .inc

                        .check2:

                                cmp dl, 50
                                jne .check3

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 2
                                mov [numBuff], rax

                                jmp .inc

                        .check3:

                                cmp dl, 51
                                jne .check4

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 3
                                mov [numBuff], rax

                                jmp .inc

                        .check4:

                                cmp dl, 52
                                jne .check5

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 4
                                mov [numBuff], rax

                                jmp .inc

                        .check5:

                                cmp dl, 53
                                jne .check6

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 5
                                mov [numBuff], rax

                                jmp .inc

                        .check6:

                                cmp dl, 54
                                jne .check7

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 6
                                mov [numBuff], rax

                                jmp .inc

                        .check7:

                                cmp dl, 55
                                jne .check8

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 7
                                mov [numBuff], rax

                                jmp .inc

                        .check8:

                                cmp dl, 56
                                jne .check9

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 8
                                mov [numBuff], rax

                                jmp .inc

                        .check9:

                                cmp dl, 57
                                jne .none

                                mov rax, [numBuff]
                                imul rax, rax, 10
                                add rax, 9
                                mov [numBuff], rax

                                jmp .inc

                        .none:
                                mov rax, [numBuff]
                                cmp rax, 0
                                jne .end

                                lea rcx, [notNum]
                                call print

                                jmp .untilNum

                        .inc:

                                add rdi, 1

                                mov rax, [bytesRead]
                                cmp rdi, rax
                                jl .toNum

        .end:

        mov rax, [numBuff]

        add rsp, 72
        ret


print:
        sub rsp, 88

        mov qword[rsp+56], rcx

        mov ecx, -11
        call [GetStdHandle]
        mov qword[rsp+64], rax

        mov rcx, qword[rsp+56]
        call getStringLength
        mov qword[rsp+72], rax

        mov rcx, qword[rsp+64]
        mov rdx, qword[rsp+56]
        mov r8d, dword[rsp+72]
        xor r9d, r9d
        mov qword[rsp+32], 0
        call [WriteFile]

        add rsp, 88
        ret

printError:
        sub rsp, 88

        mov qword[rsp+56], rcx

        mov ecx, -12
        call [GetStdHandle]
        mov qword[rsp+64], rax

        mov rcx, qword[rsp+56]
        call getStringLength
        mov qword[rsp+72], rax

        mov rcx, qword[rsp+64]
        mov rdx, qword[rsp+56]
        mov r8d, dword[rsp+72]
        xor r9d, r9d
        mov qword[rsp+32], 0
        call [WriteFile]

        add rsp, 88
        ret