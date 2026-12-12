resetConsoleCursor:
        sub rsp, 48

        mov dword[rsp+40], ecx

        mov ecx, -11
        call [GetStdHandle]
        mov rcx, rax

        mov edx, dword[rsp+40]
        call [SetConsoleCursorPosition]

        add rsp, 48
        ret



clearScreen:
        sub rsp, 40
        mov qword [rsp+32], 0

        xor rcx, rcx
        mov ecx, 0x00000000
        call resetConsoleCursor

        mov rdi, 0
.pushLine:
        lea rcx, [newline]
        call print

        mov rdi, qword[rsp+32]
        add rdi, 1
        cmp rdi, 128
        mov qword[rsp+32], rdi
        jl .pushLine

        xor rcx, rcx
        mov ecx, 0x00000000
        call resetConsoleCursor

        add rsp, 40
        ret



displayBiome:

        mov dl, [biomeMap+rcx]
        cmp dl, PLAIN
        jne .forested

        lea rcx, [PLAIN_ASC]
        call print

        jmp .done

.forested:
        cmp dl, FORESTED
        jne .tundra

        lea rcx, [FORESTED_ASC]
        call print

        jmp .done

.tundra:
        cmp dl, TUNDRA
        jne .desert

        lea rcx, [TUNDRA_ASC]
        call print

        jmp .done

.desert:
        cmp dl, DESERT
        jne .mountains

        lea rcx, [DESERT_ASC]
        call print

        jmp .done

.mountains:
        cmp dl, MOUNTAINS
        jne .done

        lea rcx, [MOUNTAINS_ASC]
        call print

.done:
        ret



displayWorld:
        sub rsp, 72
        xor rdi, rdi
        mov qword[rsp+64], rdi

 .loop:
                mov rcx, qword[rsp+64]
                call displayBiome

                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                ;Cmp dl to tiles
                cmp dl, EMPTY
                jne .lake

                lea rcx, [EMPTY_ASC]
                call print

                jmp .next

        .lake:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, LAKE
                jne .mountain

                lea rcx, [LAKE_ASC]
                call print

                jmp .next

        .mountain:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, MOUNTAIN
                jne .hill

                lea rcx, [MOUNTAIN_ASC]
                call print

                jmp .next

        .hill:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, HILL
                jne .flat

                lea rcx, [HILL_ASC]
                call print

                jmp .next

        .flat:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, FLAT
                jne .flatA

                lea rcx, [FLAT_ASC]
                call print

                jmp .next

        .flatA:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, A_CELL
                jne .flata

                lea rcx, [A_CELL_ASC]
                call print

                jmp .next

        .flata:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, a_CELL
                jne .flatB

                lea rcx, [a_CELL_ASC]
                call print

                jmp .next

        .flatB:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, B_CELL
                jne .flatb

                lea rcx, [B_CELL_ASC]
                call print

                jmp .next

        .flatb:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, b_CELL
                jne .forest

                lea rcx, [b_CELL_ASC]
                call print

                jmp .next

        .forest:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, FOREST
                jne .settlement

                lea rcx, [FOREST_ASC]
                call print

                jmp .next

        .settlement:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, SETTLEMENT
                jne .road

                lea rcx, [SETTLEMENT_ASC]
                call print

                jmp .next

        .road:
                mov rdi, qword[rsp+64]
                mov dl, [worldMap+rdi]

                cmp dl, ROAD
                jne .next

                lea rcx, [ROAD_ASC]
                call print

        .next:

        mov rdi, qword[rsp+64]
        add rdi, 1
        mov qword[rsp+64], rdi

        cmp rdi, [worldTotal]
        je .end
        jg .end

        mov rax, rdi
        xor rdx, rdx
        div qword[worldSize]
        mov rax, rdx ; moves remainder to rax

        cmp rax, 0
        jne .loop

        lea rcx, [newline]
        call print

        jmp .loop
.end:

        lea rcx, [newline]
        call print

        add rsp, 72
        ret


;Displays the tile as the height of each part
displayTile:
        sub rsp, 72

        xor rdi, rdi
        mov qword[rsp+64], rdi

 .loop:
                mov rdi, qword[rsp+64]
                mov dl, [currentHeight+rdi]

                ;Cmp dl to tiles
                cmp dl, GROUND_LVL
                jne .hillLevel

                lea rcx, [GROUND_LVL_ASC]
                call print

                jmp .next

        .hillLevel:
                cmp dl, HILL_LVL
                jne .slopeLevel

                lea rcx, [HILL_LVL_ASC]
                call print

                jmp .next

        .slopeLevel:
                cmp dl, SLOPE_LVL
                jne .cliffLevel

                lea rcx, [SLOPE_LVL_ASC]
                call print

                jmp .next

        .cliffLevel:
                cmp dl, CLIFF_LVL
                jne .mountainLevel

                lea rcx, [CLIFF_LVL_ASC]
                call print

                jmp .next

        .mountainLevel:
                cmp dl, MOUNTAIN_LVL
                jne .ridgeLevel

                lea rcx, [MOUNTAIN_LVL_ASC]
                call print

                jmp .next

        .ridgeLevel:
                cmp dl, RIDGE_LVL
                jne .summitLevel

                lea rcx, [RIDGE_LVL_ASC]
                call print

                jmp .next

        .summitLevel:
                cmp dl, SUMMIT_LVL
                jne .peakLevel

                lea rcx, [SUMMIT_LVL_ASC]
                call print

                jmp .next

        .peakLevel:
                cmp dl, PEAK_LVL
                jne .waterLevel

                lea rcx, [PEAK_LVL_ASC]
                call print

                jmp .next

        .waterLevel:
                cmp dl, WATER_LVL
                jne .next

                lea rcx, [WATER_ASC]
                call print


        .next:

        mov rdi, qword[rsp+64]
        add rdi, 1
        mov qword[rsp+64], rdi

        cmp rdi, [tileTotal]
        je .end
        jg .end

        mov rax, rdi
        xor rdx, rdx
        div qword[tileSize]
        mov rax, rdx ; moves remainder to rax

        cmp rax, 0
        jg .loop

        lea rcx, [newline]
        call print

        jmp .loop
.end:

        lea rcx, [newline]
        call print

        add rsp, 72
        ret



