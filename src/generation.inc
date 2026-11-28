generateDebug:

        xor rdi, rdi
        xor rsi, rsi
.loop:
        mov byte[worldMap+rdi], EMPTY
        mov byte[worldMap+rdi+1], LAKE
        mov byte[worldMap+rdi+2], MOUNTAIN
        mov byte[worldMap+rdi+3], HILL
        mov byte[worldMap+rdi+4], FLAT
        mov byte[worldMap+rdi+5], FOREST
        mov byte[worldMap+rdi+6], SETTLEMENT
        mov byte[worldMap+rdi+7], ROAD

        mov byte[biomeMap+rdi], sil
        mov byte[biomeMap+rdi+1], sil
        mov byte[biomeMap+rdi+2], sil
        mov byte[biomeMap+rdi+3], sil
        mov byte[biomeMap+rdi+4], sil
        mov byte[biomeMap+rdi+5], sil
        mov byte[biomeMap+rdi+6], sil
        mov byte[biomeMap+rdi+7], sil

        add rsi, 1

        add rdi, qword[worldSize]
        cmp rdi, qword[worldTotal]
        jl .loop


        mov byte[currentTile], WALL
        mov byte[currentTile+1], FLOOR
        mov byte[currentTile+2], GRASS
        mov byte[currentTile+3], TREE
        mov byte[currentTile+4], ICE
        mov byte[currentTile+5], MAGMA
        mov byte[currentTile+6], ROCK
        mov byte[currentTile+7], GOLD
        mov byte[currentTile+8], WATER

        ret

generateWorld:

        sub rsp, 56

        call worldSeedInit
        call clearScreen

        ;Generate random starting cells
        ;Iterator
        mov qword[rsp+32], 0
        ;Cells left
        mov rax, [cellNumber]
        mov qword[rsp+40], rax
        .initRandom:

                call worldRand
                mov rcx, [worldTotal]
                mov rdx, qword[rsp+32]
                sub rcx, rdx

                cmp rcx, qword[rsp+40]
                je .cell
                cmp rcx, 0
                jg .ignore
                mov rcx, 1
                .ignore:

                xor rdx, rdx
                div rcx

                mov rax, rdx

                cmp rax, qword[rsp+40]
                jae .noCell

                .cell:
                        call worldRand

                        mov rcx, qword[rsp+32]
                        test rax, 1
                        jz .ACell
                        jmp .BCell

                                .ACell:
                                        mov byte[worldMap+rcx], A_CELL
                                        jmp .dec

                                .BCell:
                                        mov byte[worldMap+rcx], B_CELL
                                        jmp .dec

                        .dec:
                        mov rcx, qword[rsp+40]
                        sub rcx, 1
                        mov qword[rsp+40], rcx
                        cmp rcx, 0
                        je .loopGen

                .noCell:

                mov rcx, qword[rsp+32]
                add rcx, 1
                mov qword[rsp+32], rcx
                cmp rcx, [worldTotal]
                jl .initRandom


        ;loop count
        mov r12, 0

        .loopGen:

                ;display the world as its generated:
                call clearScreen
                call displayWorld

                mov ecx, 800
                call [Sleep]

                ;buffer count
                mov r13, 0

                .tick:
                        mov rax, r13
                        mov dl, [worldMap+rax]

                        cmp dl, A_CELL
                        je .ATick

                        cmp dl, a_CELL
                        je .aCase

                        cmp dl, B_CELL
                        je .BTick

                        cmp dl, b_CELL
                        je .bCase

                        jmp .noTick

                        ;check top right and roll dice, repeat with right, and with bottom right
                        .ATick:
                                ;Check right side
                                mov rcx, [worldSize]
                                mov rax, r13

                                add rax, 1
                                xor rdx, rdx
                                div rcx

                                ;If on the right side, skip all right
                                cmp rdx, 0
                                je .noTick


                                        ;If in the top row, skip top right
                                        mov rax, [worldSize]
                                        mov rcx, r13

                                        cmp rcx, rax
                                        jl .checkRight

                                        ;check the top right tile
                                        mov rax, [worldSize]
                                        mov rcx, r13
                                        sub rcx, rax
                                        add rcx, 1
                                        mov dl, [worldMap+rcx]

                                        ;if B then form mountain
                                        cmp dl, B_CELL
                                        je .topRightMount

                                        cmp dl, b_CELL
                                        je .topRightMount

                                        ;if mountain then the tile we are on turns into a mountain
                                        cmp dl, MOUNTAIN
                                        je .originMount

                                        jmp .topRightTile

                                        .topRightMount:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .checkRight

                                                mov rax, [worldSize]
                                                mov rcx, r13

                                                sub rcx, rax
                                                add rcx, 1

                                                mov byte[worldMap+rcx], MOUNTAIN
                                                jmp .checkRight

                                        .topRightTile:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .checkRight

                                                mov rax, [worldSize]
                                                mov rcx, r13

                                                sub rcx, rax
                                                add rcx, 1

                                                mov byte[worldMap+rcx], A_CELL
                                                jmp .checkRight
                                .checkRight:
                                        ;Do right, we already checked right ^
                                        ;check the right tile
                                        mov rcx, r13

                                        add rcx, 1
                                        mov dl, [worldMap+rcx]

                                        ;if B then form mountain
                                        cmp dl, B_CELL
                                        je .rightMount

                                        cmp dl, b_CELL
                                        je .rightMount

                                        ;if mountain then the tile we are on turns into a mountain
                                        cmp dl, MOUNTAIN
                                        je .originMount

                                        jmp .rightTile

                                        .rightMount:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .checkBottomRight

                                                mov rcx, r13

                                                add rcx, 1

                                                mov byte[worldMap+rcx], MOUNTAIN
                                                jmp .checkBottomRight

                                        .rightTile:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .checkBottomRight

                                                mov rcx, r13

                                                add rcx, 1

                                                mov byte[worldMap+rcx], a_CELL
                                                jmp .checkBottomRight

                                .checkBottomRight:
                                        ;If in the bottom row, skip top right
                                        mov rax, [worldTotal]
                                        mov rcx, [worldSize]

                                        sub rax, rcx

                                        mov rcx, r13
                                        cmp rcx, rax
                                        jg .noTick

                                        ;check the bottom right tile
                                        mov rax, [worldSize]
                                        mov rcx, r13
                                        add rcx, rax
                                        add rcx, 1
                                        mov dl, [worldMap+rcx]

                                        ;if B then form mountain
                                        cmp dl, B_CELL
                                        je .bottomRightMount
                                        cmp dl, b_CELL
                                        je .bottomRightMount

                                        ;if mountain then the tile we are on turns into a mountain
                                        cmp dl, MOUNTAIN
                                        je .originMount

                                        jmp .bottomRightTile

                                        .bottomRightMount:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .noTick

                                                mov rax, [worldSize]
                                                mov rcx, r13

                                                add rcx, rax
                                                add rcx, 1

                                                mov byte[worldMap+rcx], MOUNTAIN
                                                jmp .noTick

                                        .bottomRightTile:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .noTick

                                                mov rax, [worldSize]
                                                mov rcx, r13

                                                add rcx, rax
                                                add rcx, 1

                                                mov byte[worldMap+rcx], a_CELL
                                                jmp .noTick

                                        .originMount:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[mountChance]

                                                ;skip if it did not hit
                                                jae .noTick

                                                mov rcx, r13
                                                mov byte[worldMap+rcx], MOUNTAIN
                                                jmp .noTick

                                jmp .noTick

                        .aCase:
                                mov rcx, r13
                                mov byte[worldMap+rcx], A_CELL
                                jmp .noTick

                        .BTick:
                                mov rcx, [worldSize]
                                mov rax, r13

                                xor rdx, rdx
                                div rcx

                                ;If on the left side, skip all left
                                cmp rdx, 0
                                je .noTick


                                        ;If in the top row, skip top left
                                        mov rax, [worldSize]
                                        mov rcx, r13

                                        cmp rcx, rax
                                        jl .checkLeft

                                        ;check the top left tile
                                        mov rax, [worldSize]
                                        mov rcx, [worldSize]
                                        sub rcx, rax
                                        sub rcx, 1
                                        mov dl, [worldMap+rcx]

                                        ;if A then form mountain
                                        cmp dl, A_CELL
                                        je .topLeftMount

                                        cmp dl, a_CELL
                                        je .topLeftMount

                                        ;if mountain then the tile we are on turns into a mountain
                                        cmp dl, MOUNTAIN
                                        je .originMount

                                        jmp .topLeftTile

                                        .topLeftMount:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .checkLeft

                                                mov rax, [worldSize]
                                                mov rcx, r13

                                                sub rcx, rax
                                                sub rcx, 1

                                                mov byte[worldMap+rcx], MOUNTAIN
                                                jmp .checkLeft

                                        .topLeftTile:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .checkLeft

                                                mov rax, [worldSize]
                                                mov rcx, r13

                                                sub rcx, rax
                                                sub rcx, 1

                                                mov byte[worldMap+rcx], B_CELL
                                                jmp .checkLeft
                                .checkLeft:
                                        ;Do Left, we already checked Left ^
                                        ;check the Left tile
                                        mov rcx, r13

                                        sub rcx, 1
                                        mov dl, [worldMap+rcx]

                                        ;if A then form mountain
                                        cmp dl, A_CELL
                                        je .leftMount

                                        cmp dl, a_CELL
                                        je .leftMount

                                        ;if mountain then the tile we are on turns into a mountain
                                        cmp dl, MOUNTAIN
                                        je .originMount

                                        jmp .leftTile

                                        .leftMount:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .checkBottomLeft

                                                mov rcx, r13

                                                sub rcx, 1

                                                mov byte[worldMap+rcx], MOUNTAIN
                                                jmp .checkBottomLeft

                                        .leftTile:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .checkBottomLeft

                                                mov rcx, r13

                                                sub rcx, 1

                                                mov byte[worldMap+rcx], B_CELL
                                                jmp .checkBottomLeft

                                .checkBottomLeft:
                                        ;If in the bottom row, skip top left
                                        mov rax, [worldTotal]
                                        mov rcx, [worldSize]

                                        sub rax, rcx

                                        mov rcx, r13
                                        cmp rcx, rax
                                        jg .noTick

                                        ;check the bottom left tile
                                        mov rax, [worldSize]
                                        mov rcx, r13
                                        add rcx, rax
                                        sub rcx, 1
                                        mov dl, [worldMap+rcx]

                                        ;if A then form mountain
                                        cmp dl, A_CELL
                                        je .bottomLeftMount

                                        cmp dl, a_CELL
                                        je .bottomLeftMount

                                        ;if mountain then the tile we are on turns into a mountain
                                        cmp dl, MOUNTAIN
                                        je .originMount

                                        jmp .bottomLeftTile

                                        .bottomLeftMount:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .noTick

                                                mov rax, [worldSize]
                                                mov rcx, r13

                                                add rcx, rax
                                                sub rcx, 1

                                                mov byte[worldMap+rcx], MOUNTAIN
                                                jmp .noTick

                                        .bottomLeftTile:
                                                ;25% chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[cellChance]

                                                ;skip if it did not hit
                                                jae .noTick

                                                mov rax, [worldSize]
                                                mov rcx, r13

                                                add rcx, rax
                                                sub rcx, 1

                                                mov byte[worldMap+rcx], b_CELL
                                                jmp .noTick

                                jmp .noTick

                .bCase:
                                mov rcx, r13
                                mov byte[worldMap+rcx], B_CELL
                                jmp .noTick


                .noTick:

                        add r13, 1

                        cmp r13, [worldTotal]
                        jl .tick

                add r12, 1

                cmp r12, [tickTotal]
                jl .loopGen




        ;turn ?? into ~~ and A and B into land tiles
        xor r12, r12
        .clearGen:
                mov rcx, r12
                mov dl, [worldMap+rcx]

                cmp dl, A_CELL
                je .cleanAB

                cmp dl, B_CELL
                je .cleanAB

                cmp dl, EMPTY
                je .cleanEmpty

                jmp .cleanNext

                .cleanAB:
                        mov rcx, r12
                        mov byte[worldMap+rcx], FLAT

                        jmp .cleanNext

                .cleanEmpty:
                        mov rcx, r12
                        mov byte[worldMap+rcx], LAKE

                        jmp .cleanNext

                .cleanNext:

                add r12, 1
                cmp r12, [worldTotal]
                jl .clearGen

        ;turn into biome map and tiles
        .mapBiomes:
                ;do later

        ;create seeds for each tile
        xor r12, r12
        .genSeeds:
                call worldRand
                mov rcx, r12
                mov [seedMap+rcx], rax

                add r12, 1
                cmp r12, [worldTotal]
                jl .genSeeds


        add rsp, 56
        ret

loadWorldMap:

        ret

loadTileSeed:

        ret