W_KEY           equ 0x57
A_KEY           equ 0x41
S_KEY           equ 0x53
D_KEY           equ 0x44

E_KEY           equ 0x45
Q_KEY           equ 0x51
F_KEY           equ 0x46

SPACE_KEY       equ 0x20
ESCAPE_KEY      equ 0x1B
RETURN_KEY      equ 0x0D
SHIFT_KEY       equ 0x10
LEFT_CTRL_KEY   equ 0xA2

LEFT_MOUSE_KEY  equ 0x01
RIGHT_MOUSE_KEY equ 0x02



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

pollKeyboard:
        sub rsp, 40

                mov rcx, W_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .aCheckKey

                mov byte[keyIn], W_KEY

                jmp .spaceCheckKey

        .aCheckKey:
                mov rcx, A_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .sCheckKey

                mov byte[keyIn], A_KEY

                jmp .spaceCheckKey

        .sCheckKey:
                mov rcx, S_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .dCheckKey

                mov byte[keyIn], S_KEY

                jmp .spaceCheckKey

        .dCheckKey:
                mov rcx, D_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .eCheckKey

                mov byte[keyIn], D_KEY

                jmp .spaceCheckKey

        .eCheckKey:
                mov rcx, E_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .qCheckKey

                mov byte[keyIn], E_KEY

                jmp .spaceCheckKey

        .qCheckKey:
                mov rcx, Q_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .fCheckKey

                mov byte[keyIn], Q_KEY

                jmp .spaceCheckKey

        .fCheckKey:
                mov rcx, F_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .noKey

                mov byte[keyIn], F_KEY
                jmp .spaceCheckKey

         .noKey:
                mov byte[keyIn], 0


        .spaceCheckKey:
                mov rcx, SPACE_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .escapeCheckKey

                mov byte[specialIn], SPACE_KEY

                jmp .checkLeftMouse

        .escapeCheckKey:
                mov rcx, ESCAPE_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jne .returnCheckKey

                mov byte[specialIn], ESCAPE_KEY

                jmp .checkLeftMouse

        .returnCheckKey:
                mov rcx, RETURN_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .shiftCheckKey

                mov byte[specialIn], RETURN_KEY

                jmp .checkLeftMouse

        .shiftCheckKey:
                mov rcx, SHIFT_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .leftCtrlCheckKey

                mov byte[specialIn], SHIFT_KEY

                jmp .checkLeftMouse

        .leftCtrlCheckKey:
                mov rcx, LEFT_CTRL_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .noSpecial

                mov byte[specialIn], LEFT_CTRL_KEY

                jmp .checkLeftMouse
        .noSpecial:
                mov byte[specialIn], 0


        .checkLeftMouse:
                mov rcx, LEFT_MOUSE_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .checkRightMouse

                mov byte[mouseIn], LEFT_MOUSE_KEY

                jmp .noKeyFound

        .checkRightMouse:
                mov rcx, RIGHT_MOUSE_KEY
                call [GetAsyncKeyState]
                cmp ax, 0x8000
                jb .noMouse

                mov byte[mouseIn], RIGHT_MOUSE_KEY

                jmp .noKeyFound
        .noMouse:
                mov byte[mouseIn], 0

        .noKeyFound:


        add rsp, 40
        ret