worldSeedInit:
        sub rsp, 40

        lea rcx, [seedMsg]
        call print

        lea rcx, [input]
        call readInt

        mov [worldSeed], rax

        add rsp, 40
        ret



worldRand:
        sub rsp, 56

        mov rax, qword[worldSeed]
        mov rcx, qword[worldSeedCount]

        xor rax, rcx

        mov rdx, 2654435761
        imul rax, rdx

        shr rax, 16
        and rax, 0xFFFF

        cmp rax, 0
        jne .end
        mov rax, 1

 .end:
        mov rcx, qword[worldSeedCount]
        add rcx, 1
        mov qword[worldSeedCount], rcx

        add rsp, 56
        ret



;takes rcx
seedRand:
        sub rsp, 56

        mov rax, rcx
        mov rcx, qword[seedCount]

        xor rax, rcx

        mov rdx, 2654435761
        imul rax, rdx

        shr rax, 16
        and rax, 0xFFFF

        cmp rax, 0
        jne .end
        mov rax, 1

 .end:
        mov rcx, qword[seedCount]
        add rcx, 1
        mov qword[seedCount], rcx

        add rsp, 56
        ret