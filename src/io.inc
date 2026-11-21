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

        mov qword[rsp+56], rcx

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