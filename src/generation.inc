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
        mov byte[currentTile+1], TREE
        mov byte[currentTile+2], WATER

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
                mov ecx, 0x00000000
                call resetConsoleCursor
                call displayWorld

                mov ecx, 400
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

                        cmp dl, HILL
                        je .hillCase

                        jmp .noTick

                        ;check top right and roll dice, repeat with right, and with bottom right
                        .ATick:
                                ;ChFeck right side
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

                                        cmp dl, HILL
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

                                        cmp dl, HILL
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

                                        cmp dl, HILL
                                        je .bottomRightMount

                                        ;if mountain then the tile we are on turns into a mountain
                                        cmp dl, MOUNTAIN
                                        je .originMount

                                        jmp .bottomRightTile

                                        .bottomRightMount:
                                                ;chance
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
                                                ;chance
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
                                                ;chance
                                                call worldRand
                                                xor rdx, rdx
                                                mov rcx, 100
                                                div rcx
                                                cmp rdx, qword[mountChance]

                                                ;skip if it did not hit
                                                jae .noTick

                                                mov rcx, r13
                                                mov byte[worldMap+rcx], HILL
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

                                        cmp dl, HILL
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

                                        cmp dl, HILL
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

                                        cmp dl, HILL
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

                .hillCase:
                                ;chance
                                call worldRand
                                xor rdx, rdx
                                mov rcx, 100
                                div rcx
                                cmp rdx, qword[hillChance]

                                ;skip if it did not hit
                                jae .noTick

                                mov rcx, r13
                                mov byte[worldMap+rcx], MOUNTAIN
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

                        .checkUpForest:
                                mov rcx, r12
                                mov rdx, [tileSize]
                                cmp rcx, rdx
                                jl .checkDownForest

                                sub rcx, rdx
                                mov dl, [worldMap+rcx]

                                cmp dl, HILL
                                je .placeForest
                                cmp dl, MOUNTAIN
                                je .placeForest

                        .checkDownForest:
                                mov rcx, r12
                                mov rdx, [tileTotal]
                                mov rax, [tileSize]
                                sub rdx, rax
                                cmp rcx, rdx
                                jge .checkLeftForest

                                add rcx, rax
                                mov dl, [worldMap+rcx]

                                cmp dl, HILL
                                je .placeForest
                                cmp dl, MOUNTAIN
                                je .placeForest

                        .checkLeftForest:
                                mov rax, r12
                                mov rcx, [tileSize]
                                xor rdx, rdx
                                div rcx
                                cmp rdx, 0
                                je .checkRightForest

                                mov rcx, r12
                                sub rcx, 1
                                mov dl, [worldMap+rcx]

                                cmp dl, HILL
                                je .placeForest
                                cmp dl, MOUNTAIN
                                je .placeForest

                        .checkRightForest:
                                mov rax, r12
                                mov rcx, [tileSize]
                                xor rdx, rdx
                                div rcx
                                mov rcx, [tileSize]
                                sub rcx, 1
                                cmp rdx, rcx
                                je .placeLand

                                mov rcx, r12
                                add rcx, 1
                                mov dl, [worldMap+rcx]

                                cmp dl, HILL
                                je .placeForest
                                cmp dl, MOUNTAIN
                                je .placeForest

                        jmp .placeLand

                        .placeForest:
                                mov rcx, r12
                                mov byte[worldMap+rcx], FOREST

                                jmp .cleanNext

                        .placeLand:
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
                mov [seedMap+rcx*8], rax

                add r12, 1
                cmp r12, [worldTotal]
                jl .genSeeds


        add rsp, 56
        ret



loadWorldMap:

        ret


;takes rcx in as the current tile number
loadTileSeed:
        sub rsp, 120

        ;store the current tile in rsp+64
        mov qword[rsp+64], rcx

        call clearCurrentTile

        ;reset the seedCount
        mov qword[seedCount], 0

        .generateElevation:

                .fillLand:
                        mov rdx, 0
                        .fillLandTile:
                                mov byte[currentHeight+rdx], GROUND_LVL
                                mov byte[currentTile+rdx], OPEN

                                add rdx, 1
                                cmp rdx, [tileTotal]
                                jl .fillLandTile


                ;skip if 'lake' or 'flat'
                mov rcx, qword[rsp+64]
                mov dl, [worldMap+rcx]
                cmp dl, LAKE
                je .fillOcean
                cmp dl, MOUNTAIN
                je .generateMountain
                cmp dl, HILL
                je .generateMountain

                jmp .generateTiles

                .fillOcean:
                        mov rdx, 0
                        .fillOceanTile:
                                mov byte[currentHeight+rdx], WATER_LVL
                                mov byte[currentTile+rdx], WATER

                                add rdx, 1
                                cmp rdx, [tileTotal]
                                jl .fillOceanTile
                        jmp .generateTiles

                ;We do the steps to generate a mountain now whether it is just a hill or not
                ;Afterwards we edit values if we want it to be a hill
                .generateMountain:
                        ;Loop through and place where we want the peaks of the mountains
                        ;loop counter:
                        mov qword[rsp+72], 0
                        ;peaks left
                        mov rcx, [peakNum]
                        mov qword[rsp+80], rcx

                        mov rcx, qword[rsp+64]
                        mov dl, [worldMap+rcx]
                        cmp dl, HILL
                        je .formPeaks

                        ;Place peaks if there are adjacent mountains
                        .formTopPeak:
                                mov rcx, qword[rsp+64]
                                mov rdx, [tileSize]

                                cmp rcx, rdx
                                jl .formBottomPeak
                                sub rcx, rdx

                                mov dl, [worldMap+rcx]
                                cmp dl, MOUNTAIN
                                jne .formBottomPeak

                                mov rax, [tileSize]
                                xor rdx, rdx
                                mov rcx, 2
                                div rcx
                                mov rcx, rax

                                mov byte [currentHeight+rcx], PEAK_LVL

                                mov rdx, qword[rsp+80]
                                mov rcx, [peakNum]
                                sub rcx, rdx
                                mov qword[peakList+rcx*8], rax

                                mov rcx, qword[rsp+80]
                                sub rcx, 1
                                mov qword[rsp+80], rcx

                        .formBottomPeak:
                                mov rcx, qword[rsp+64]
                                mov rdx, [tileSize]
                                add rcx, rdx

                                cmp rcx, [tileTotal]
                                jg .formLeftPeak

                                mov dl, [worldMap+rcx]
                                cmp dl, MOUNTAIN
                                jne .formLeftPeak

                                mov rax, [tileSize]
                                xor rdx, rdx
                                mov rcx, 2
                                div rcx
                                mov rdx, rax

                                mov rax, [tileTotal]
                                mov rcx, [tileSize]
                                sub rax, rcx
                                add rax, rdx

                                mov byte [currentHeight+rax], PEAK_LVL

                                mov rdx, qword[rsp+80]
                                mov rcx, [peakNum]
                                sub rcx, rdx
                                mov qword[peakList+rcx*8], rax

                                mov rcx, qword[rsp+80]
                                sub rcx, 1
                                mov qword[rsp+80], rcx

                        .formLeftPeak:
                                mov rax, qword[rsp+64]
                                xor rdx, rdx
                                mov rcx, [tileSize]
                                div rcx

                                cmp rdx, 0
                                je .formRightPeak

                                mov rcx, qword[rsp+64]
                                sub rcx, 1
                                mov dl, [worldMap+rcx]
                                cmp dl, MOUNTAIN
                                jne .formRightPeak

                                mov rax, [tileSize]
                                xor rdx, rdx
                                mov rcx, 2
                                div rcx

                                mov rcx, [tileSize]
                                imul rcx, rax

                                mov rax, rcx
                                mov byte [currentHeight+rax], PEAK_LVL

                                mov rdx, qword[rsp+80]
                                mov rcx, [peakNum]
                                sub rcx, rdx
                                mov qword[peakList+rcx*8], rax

                                mov rcx, qword[rsp+80]
                                sub rcx, 1
                                mov qword[rsp+80], rcx

                        .formRightPeak:
                                mov rax, qword[rsp+64]
                                xor rdx, rdx
                                mov rcx, [tileSize]
                                div rcx

                                mov rcx, [tileSize]
                                sub rcx, 1
                                cmp rdx, rcx
                                je .formPeaks

                                mov rcx, qword[rsp+64]
                                add rcx, 1
                                mov dl, [worldMap+rcx]
                                cmp dl, MOUNTAIN
                                jne .formPeaks

                                mov rax, [tileSize]
                                xor rdx, rdx
                                mov rcx, 2
                                div rcx

                                mov rcx, [tileSize]
                                imul rcx, rax
                                mov rdx, [tileSize]
                                sub rdx, 1
                                add rcx, rdx

                                mov rax, rcx
                                mov byte [currentHeight+rax], PEAK_LVL

                                mov rdx, qword[rsp+80]
                                mov rcx, [peakNum]
                                sub rcx, rdx
                                mov qword[peakList+rcx*8], rax

                                mov rcx, qword[rsp+80]
                                sub rcx, 1
                                mov qword[rsp+80], rcx

                        .formPeaks:

                                ; if we are on the first seven rows then skip
                                mov rcx, qword[rsp+72]
                                mov rdx, [tileSize]
                                imul rdx, rdx, 8
                                cmp rcx, rdx
                                jl .noPeak

                                ; if we are on the last seven rows then skip
                                mov rcx, [tileSize]
                                mov rdx, [tileTotal]
                                imul rcx, rcx, 8
                                sub rdx, rcx

                                mov rcx, qword[rsp+72]
                                cmp rcx, rdx
                                jg .noPeak

                                ; if we are on the either sides last seven columns then skip
                                mov rax, qword[rsp+72]
                                mov rcx, [tileSize]
                                xor rdx, rdx
                                div rcx

                                ; if we are on the left side skip
                                cmp rdx, 8
                                jl .noPeak

                                ; if we are on the right side skip
                                mov rcx, [tileSize]
                                sub rcx, 9
                                cmp rdx, rcx
                                jg .noPeak


                                ;Now that we know we can place, perform a random check
                                mov rcx, qword[rsp+64]
                                mov rcx, [seedMap+rcx*8]
                                call seedRand

                                mov rcx, [tileTotal]

                                ; divide the random number by the total amount of available tiles
                                xor rdx, rdx
                                div rcx

                                mov rcx, qword[rsp+80]
                                cmp rdx, rcx
                                jae .noPeak

                                mov rcx, qword[rsp+72]
                                mov dl, [currentHeight+rcx]
                                cmp dl, PEAK_LVL
                                je .noPeak

                                .peak:

                                        mov rcx, qword[rsp+72]
                                        mov byte[currentHeight+rcx], PEAK_LVL

                                        mov rdx, qword[rsp+80]
                                        mov rax, [peakNum]
                                        sub rax, rdx
                                        mov qword[peakList+rax*8], rcx

                                        ;decrement our peaks count and check to see if we have placed everything
                                        mov rcx, qword[rsp+80]
                                        sub rcx, 1
                                        cmp rcx, 0
                                        mov qword[rsp+80], rcx
                                        mov rcx, qword[rsp+72]
                                        mov qword[rsp+72], 0
                                        je .formRidges
                                        mov qword[rsp+72], rcx

                                .noPeak:

                                mov rcx, qword[rsp+72]
                                add rcx, 1
                                mov qword[rsp+72], rcx
                                cmp rcx, [tileTotal]
                                jl .formPeaks
                                ;reset to 0 and preform loop again

                                mov qword[rsp+72], 0
                                jmp .formPeaks


                        ;Connect the closest peaks to form ridges
                        ;loop counter
                        mov qword[rsp+72], 0
                        .formRidges:
                                ;if a peak, then path
                                mov rcx, qword[rsp+72]
                                mov dl, [currentHeight+rcx]
                                cmp dl, PEAK_LVL
                                jne .skipPath


                                ; decide the closest point (uses rsp+80 as min distance)

                                ;end path spot
                                mov qword[rsp+88], -1
                                ;min distance so far & current path spot
                                mov rcx, [maxRing]
                                add rcx, 1
                                mov qword[rsp+80], rcx
                                ;close iterator
                                mov qword[rsp+96], 0
                                .findClosest:
                                        mov rax, qword[rsp+96]
                                        mov rcx, qword[peakList+rax*8]
                                        mov rax, qword[rsp+72]
                                        ;if this is the same peak that we are on, skip it
                                        cmp rcx, rax
                                        je .skipCheck

                                                ;find horizontal distance
                                                mov rax, qword[rsp+72]
                                                xor rdx, rdx
                                                mov rcx, [tileSize]
                                                div rcx
                                                ;store the original point's horizontal distance
                                                mov r8, rdx

                                                mov rcx, qword[rsp+96]
                                                mov rax, qword[peakList+rcx*8]
                                                xor rdx, rdx
                                                mov rcx, [tileSize]
                                                div rcx
                                                ;store the pathed point's horizontal distance
                                                mov r9, rdx

                                                sub r8, r9
                                                cmp r8, 0
                                                jge .verticalPath
                                                neg r8

                                        .verticalPath:

                                                ;find vertical distance
                                                mov rax, qword[rsp+72]
                                                xor rdx, rdx
                                                mov rcx, [tileSize]
                                                div rcx
                                                ;store the original point's vertical distance
                                                mov r11, rax

                                                mov rcx, qword[rsp+96]
                                                mov rax, qword[peakList+rcx*8]
                                                xor rdx, rdx
                                                mov rcx, [tileSize]
                                                div rcx
                                                ;store the pathed point's vertical distance
                                                mov r12, rax

                                                sub r11, r12
                                                cmp r11, 0
                                                jge .comparePath
                                                neg r11

                                        .comparePath:

                                        add r8, r11
                                        mov rcx, qword[rsp+80]
                                        cmp r8, rcx
                                        jge .skipCheck

                                        mov qword[rsp+80], r8
                                        mov rax, qword[rsp+96]
                                        mov rcx, [peakList+rax*8]
                                        mov qword[rsp+88], rcx


                                        .skipCheck:

                                        mov rcx, qword[rsp+96]
                                        add rcx, 1
                                        mov qword[rsp+96], rcx
                                        cmp rcx, [peakNum]
                                        jl .findClosest


                                mov rcx, qword[rsp+88]
                                cmp rcx, 0
                                jl .skipPath

                                mov rcx, qword[rsp+72]
                                mov qword[rsp+80], rcx


                                ;STORE THE HORIZONTAL DISTANCE
                                mov rax, qword[rsp+72]
                                xor rdx, rdx
                                mov rcx, [tileSize]
                                div rcx
                                ;store the original point's horizontal distance
                                mov r8, rdx
                                mov rax, qword[rsp+88]
                                xor rdx, rdx
                                mov rcx, [tileSize]
                                div rcx
                                ;store the pathed point's horizontal distance
                                mov r9, rdx
                                sub r8, r9
                                mov qword[rsp+96], r8

                                ;STORE THE VERTICAL DISTANCE
                                mov rax, qword[rsp+72]
                                xor rdx, rdx
                                mov rcx, [tileSize]
                                div rcx
                                ;store the original point's vertical distance
                                mov r8, rax
                                mov rax, qword[rsp+88]
                                xor rdx, rdx
                                mov rcx, [tileSize]
                                div rcx
                                ;store the pathed point's vertical distance
                                mov r9, rax
                                sub r8, r9
                                mov qword[rsp+104], r8

                                ; create a path between two peaks (uses rsp+80 as current path spot)
                                .path:

                                        ;decide if we should move up, down, right, or left to get to the closest peak
                                        mov rcx, qword[rsp+96]
                                        mov rdx, qword[rsp+104]

                                                cmp rcx, 0
                                                jge .checkVertNeg
                                                neg rcx

                                        .checkVertNeg:

                                                cmp rdx, 0
                                                jge .compareXY
                                                neg rdx

                                        .compareXY:

                                                cmp rcx, rdx
                                                jae .checkHorz
                                                jmp .checkVert

                                        .checkHorz:
                                                mov rcx, qword[rsp+96]
                                                cmp rcx, 0
                                                jl .moveRight
                                                je .incPath
                                                jg .moveLeft

                                        .checkVert:
                                                mov rcx, qword[rsp+104]
                                                cmp rcx, 0
                                                jl .moveDown
                                                je .incPath
                                                jg .moveUp

                                        .moveUp:
                                                mov rcx, qword[rsp+104]
                                                sub rcx, 1
                                                mov qword[rsp+104], rcx

                                                mov rcx, qword[rsp+80]
                                                mov rdx, [tileSize]
                                                sub rcx, rdx
                                                mov qword[rsp+80], rcx

                                                mov dl, [currentHeight+rcx]
                                                cmp dl, PEAK_LVL
                                                je .incPath

                                                mov byte[currentHeight+rcx], PEAK_LVL
                                                jmp .incPath

                                        .moveRight:
                                                mov rcx, qword[rsp+96]
                                                add rcx, 1
                                                mov qword[rsp+96], rcx

                                                mov rcx, qword[rsp+80]
                                                add rcx, 1
                                                mov qword[rsp+80], rcx

                                                mov dl, [currentHeight+rcx]
                                                cmp dl, PEAK_LVL
                                                je .incPath

                                                mov byte[currentHeight+rcx], PEAK_LVL
                                                jmp .incPath

                                        .moveDown:
                                                mov rcx, qword[rsp+104]
                                                add rcx, 1
                                                mov qword[rsp+104], rcx

                                                mov rcx, qword[rsp+80]
                                                mov rdx, [tileSize]
                                                add rcx, rdx
                                                mov qword[rsp+80], rcx

                                                mov dl, [currentHeight+rcx]
                                                cmp dl, PEAK_LVL
                                                je .incPath

                                                mov byte[currentHeight+rcx], PEAK_LVL
                                                jmp .incPath

                                        .moveLeft:
                                                mov rcx, qword[rsp+96]
                                                sub rcx, 1
                                                mov qword[rsp+96], rcx

                                                mov rcx, qword[rsp+80]
                                                sub rcx, 1
                                                mov qword[rsp+80], rcx

                                                mov dl, [currentHeight+rcx]
                                                cmp dl, PEAK_LVL
                                                je .incPath

                                                mov byte[currentHeight+rcx], PEAK_LVL

                                        .incPath:
                                                ;check if we have arrived to the peak
                                                mov rcx, qword[rsp+96]
                                                cmp rcx, 0
                                                jne .path

                                                mov rcx, qword[rsp+104]
                                                cmp rcx, 0
                                                jne .path

                                .skipPath:

                                mov rcx, qword[rsp+72]
                                add rcx, 1
                                mov qword[rsp+72], rcx
                                cmp rcx, [tileTotal]
                                jl .formRidges

                        ;Fix any tiles that step up more than 1 from an adjecent
                        ;loop count:
                        mov qword[rsp+72], 0
                        ;Fixed Count
                        mov qword[rsp+80], 0
                        ;0-No raise 1-Raise
                        mov qword[rsp+88], 0
                        .formSlopes:

                                ; if we are on the first five rows then skip raise
                                mov rcx, qword[rsp+72]
                                mov rdx, [tileSize]
                                imul rdx, rdx, 7
                                cmp rcx, rdx
                                jl .noRaise

                                ; if we are on the last five rows then skip raise
                                mov rcx, [tileSize]
                                mov rdx, [tileTotal]
                                imul rcx, rcx, 7
                                sub rdx, rcx

                                mov rcx, qword[rsp+72]
                                cmp rcx, rdx
                                jge .noRaise

                                ; if we are on the either sides last five columns then skip  raise
                                mov rax, qword[rsp+72]
                                mov rcx, [tileSize]
                                xor rdx, rdx
                                div rcx

                                ; if we are on the left side skip raise
                                cmp rdx, 7
                                jl .noRaise

                                ; if we are on the right side skip  raise
                                mov rcx, [tileSize]
                                sub rcx, 8
                                cmp rdx, rcx
                                jge .noRaise

                                mov rcx, qword[rsp+64]
                                mov rcx, [seedMap+rcx*8]
                                call seedRand
                                mov rcx, 100
                                xor rdx, rdx
                                div rcx

                                cmp rdx, [raiseChance]
                                jge .noRaise

                                mov qword[rsp+88], 1


                                .noRaise:
                                ; if we are on the first row then skip top checks
                                mov rcx, qword[rsp+72]
                                mov rdx, [tileSize]
                                cmp rcx, rdx
                                jl .slopeLeft

                                ; if we are on the either sides last column then skip
                                mov rax, qword[rsp+72]
                                mov rcx, [tileSize]
                                xor rdx, rdx
                                div rcx

                                ; if we are on the left side skip
                                cmp rdx, 0
                                je .slopeTop


                                mov rax, qword[rsp+72]
                                mov dl, [currentHeight+rax]
                                add dl, 1

                                        mov rcx, [tileSize]
                                        sub rax, rcx
                                        sub rax, 1
                                        cmp dl, [currentHeight+rax]
                                        jae .slopeTop


                                        .subTopLeft:
                                                mov dl, [currentHeight+rax]
                                                sub dl, 1
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1


                                .slopeTop:

                                        mov rax, qword[rsp+72]
                                        mov dl, [currentHeight+rax]
                                        add dl, 1

                                        mov rcx, [tileSize]
                                        sub rax, rcx
                                        cmp dl, [currentHeight+rax]
                                        jae .slopeTopRight

                                        mov rcx, qword[rsp+88]
                                        cmp rcx, 0
                                        je .subTop
                                        jne .equTop

                                        .subTop:
                                                mov dl, [currentHeight+rax]
                                                sub dl, 1
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                                jmp .slopeTopRight

                                        .equTop:
                                                mov dl, [currentHeight+rax]
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                .slopeTopRight:
                                        mov rax, qword[rsp+72]
                                        add rax, 1
                                        mov rcx, [tileSize]
                                        xor rdx, rdx
                                        div rcx

                                        ; if we are on the right side skip
                                        cmp rdx, 0
                                        je .slopeLeft

                                        mov rax, qword[rsp+72]
                                        mov dl, [currentHeight+rax]
                                        add dl, 1

                                        mov rcx, [tileSize]
                                        sub rax, rcx
                                        add rax, 1
                                        cmp dl, [currentHeight+rax]
                                        jae .slopeLeft


                                        .subTopRight:
                                                mov dl, [currentHeight+rax]
                                                sub dl, 1
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                .slopeLeft:
                                        mov rax, qword[rsp+72]
                                        mov rcx, [tileSize]
                                        xor rdx, rdx
                                        div rcx

                                        ; if we are on the left side skip Left
                                        cmp rdx, 0
                                        je .slopeRight

                                        mov rax, qword[rsp+72]
                                        mov dl, [currentHeight+rax]
                                        add dl, 1

                                        sub rax, 1
                                        cmp dl, [currentHeight+rax]
                                        jae .slopeRight

                                       mov rcx, qword[rsp+88]
                                        cmp rcx, 0
                                        je .subLeft
                                        jne .equLeft

                                        .subLeft:
                                                mov dl, [currentHeight+rax]
                                                sub dl, 1
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                                jmp .slopeRight

                                        .equLeft:
                                                mov dl, [currentHeight+rax]
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                .slopeRight:
                                        mov rax, qword[rsp+72]
                                        add rax, 1
                                        mov rcx, [tileSize]
                                        xor rdx, rdx
                                        div rcx

                                        ; if we are on the right side skip
                                        cmp rdx, 0
                                        je .slopeBottomLeft

                                        mov rax, qword[rsp+72]
                                        mov dl, [currentHeight+rax]
                                        add dl, 1

                                        add rax, 1
                                        cmp dl, [currentHeight+rax]
                                        jae .slopeBottomLeft

                                        mov rcx, qword[rsp+88]
                                        cmp rcx, 0
                                        je .subRight
                                        jne .equRight

                                        .subRight:
                                                mov dl, [currentHeight+rax]
                                                sub dl, 1
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                                jmp .slopeBottomLeft

                                        .equRight:
                                                mov dl, [currentHeight+rax]
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                .slopeBottomLeft:

                                        ; if we are on the last row then skip
                                        mov rcx, [tileSize]
                                        mov rdx, [tileTotal]
                                        sub rdx, rcx

                                        mov rcx, qword[rsp+72]
                                        cmp rcx, rdx
                                        jge .noSlope

                                        mov rax, qword[rsp+72]
                                        mov rcx, [tileSize]
                                        xor rdx, rdx
                                        div rcx

                                        ; if we are on the left side skip Left
                                        cmp rdx, 0
                                        je .slopeBottom

                                        mov rax, qword[rsp+72]
                                        mov dl, [currentHeight+rax]
                                        add dl, 1

                                        mov rcx, [tileSize]
                                        add rax, rcx
                                        sub rax, 1
                                        cmp dl, [currentHeight+rax]
                                        jae .slopeBottom

                                        .subBottomLeft:
                                                mov dl, [currentHeight+rax]
                                                sub dl, 1
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1


                                .slopeBottom:
                                        ; if we are on the last row then skip
                                        mov rcx, [tileSize]
                                        mov rdx, [tileTotal]
                                        sub rdx, rcx

                                        mov rcx, qword[rsp+72]
                                        cmp rcx, rdx
                                        jge .noSlope

                                        mov rax, qword[rsp+72]
                                        mov dl, [currentHeight+rax]
                                        add dl, 1

                                        mov rcx, [tileSize]
                                        add rax, rcx
                                        cmp dl, [currentHeight+rax]
                                        jae .slopeBottomRight

                                        mov rcx, qword[rsp+88]
                                        cmp rcx, 0
                                        je .subBottom
                                        jne .equBottom

                                        .subBottom:
                                                mov dl, [currentHeight+rax]
                                                sub dl, 1
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                                jmp .slopeBottomRight

                                        .equBottom:
                                                mov dl, [currentHeight+rax]
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                .slopeBottomRight:
                                        ; if we are on the last row then skip
                                        mov rcx, [tileSize]
                                        mov rdx, [tileTotal]
                                        sub rdx, rcx

                                        mov rcx, qword[rsp+72]
                                        cmp rcx, rdx
                                        jge .noSlope

                                        mov rax, qword[rsp+72]
                                        add rax, 1
                                        mov rcx, [tileSize]
                                        xor rdx, rdx
                                        div rcx

                                        ; if we are on the right side skip
                                        cmp rdx, 0
                                        je .noSlope

                                        mov rax, qword[rsp+72]
                                        mov dl, [currentHeight+rax]
                                        add dl, 1

                                        mov rcx, [tileSize]
                                        add rax, rcx
                                        add rax, 1
                                        cmp dl, [currentHeight+rax]
                                        jae .noSlope

                                        .subBottomRight:
                                                mov dl, [currentHeight+rax]
                                                sub dl, 1
                                                mov rax, qword[rsp+72]
                                                mov byte[currentHeight+rax], dl

                                                mov qword[rsp+80], 1

                                                jmp .noSlope

                                .noSlope:

                                mov qword[rsp+88], 0

                                mov rcx, qword[rsp+72]
                                add rcx, 1
                                mov qword[rsp+72], rcx

                                cmp rcx, [tileTotal]
                                jl .formSlopes

                                mov qword[rsp+72], 0
                                mov rcx, qword[rsp+80]
                                cmp rcx, 0
                                mov qword[rsp+80], 0
                                jg .formSlopes




                        ;if not a hill move on to the next step
                        mov rcx, qword[rsp+64]
                        mov dl, [worldMap+rcx]
                        cmp dl, HILL
                        jne .generateTiles

                mov qword[rsp+72], 0
                .fixToHill:
                        ;loop through the tile once and turn any tiles above height 2 into height 2 tiles
                        mov rcx, qword[rsp+72]
                        mov dl, [currentHeight+rcx]
                        cmp dl, HILL_LVL
                        jle .incHill

                        mov [currentHeight+rcx], HILL_LVL

                        .incHill:
                        mov rcx, qword[rsp+72]
                        add rcx, 1
                        mov qword[rsp+72], rcx
                        cmp rcx, [tileTotal]
                        jl .fixToHill

        .generateTiles:
                ;Eventually generate things like dungeons, trees, stairs, etc
                mov rcx, qword[rsp+64]
                mov dl, [worldMap+rcx]
                cmp dl, FOREST
                jne .endTile

                 mov qword[rsp+72], 0
                 mov rcx, [treeNum]
                 mov qword[rsp+80], rcx
                .formTrees:

                        ; if we are on the first row then skip
                        mov rcx, qword[rsp+72]
                        mov rdx, [tileSize]
                        cmp rcx, rdx
                        jl .noTree

                        ; if we are on the last row then skip
                        mov rcx, [tileSize]
                        mov rdx, [tileTotal]
                        sub rdx, rcx

                        mov rcx, qword[rsp+72]
                        cmp rcx, rdx
                        jg .noTree

                        ; if we are on the either sides last column then skip
                        mov rax, qword[rsp+72]
                        mov rcx, [tileSize]
                        xor rdx, rdx
                        div rcx

                        ; if we are on the left side skip
                        cmp rdx, 1
                        jl .noTree

                        ; if we are on the right side skip
                        mov rcx, [tileSize]
                        sub rcx, 2
                        cmp rdx, rcx
                        jg .noTree


                        ;Now that we know we can place, perform a random check
                        mov rcx, qword[rsp+64]
                        mov rcx, [seedMap+rcx*8]
                        call seedRand

                        mov rcx, [tileTotal]

                        ; divide the random number by the total amount of available tiles
                        xor rdx, rdx
                        div rcx

                        mov rcx, qword[rsp+80]
                        cmp rdx, rcx
                        jae .noTree

                        mov rcx, qword[rsp+72]
                        mov dl, [currentTile+rcx]
                        cmp dl, TREE
                        je .noTree

                        .tree:

                                mov rcx, qword[rsp+72]
                                mov byte[currentTile+rcx], TREE

                                ;decrement our tree count and check to see if we have placed everything
                                mov rcx, qword[rsp+80]
                                sub rcx, 1
                                cmp rcx, 0
                                mov qword[rsp+80], rcx
                                mov rcx, qword[rsp+72]
                                mov qword[rsp+72], 0
                                je .endTile
                                mov qword[rsp+72], rcx

                        .noTree:

                        mov rcx, qword[rsp+72]
                        add rcx, 1
                        mov qword[rsp+72], rcx
                        cmp rcx, [tileTotal]
                        jl .formTrees
                        ;reset to 0 and preform loop again

                        mov qword[rsp+72], 0
                        jmp .formTrees

        .endTile:


        add rsp, 120
        ret

clearCurrentTile:
        mov rdx, 0
        .clearCurrent:
                mov byte[currentHeight+rdx], 0
                mov byte[currentTile+rdx], 0

                add rdx, 1
                cmp rdx, [tileTotal]
                jl .clearCurrent

        ret