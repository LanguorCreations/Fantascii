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

                lea rcx, [OPEN_ASC]
                call print

                jmp .next

        .hillLevel:
                cmp dl, HILL_LVL
                jne .slopeLevel

                lea rcx, [HILL_LVL_ASC]
                call print

                lea rcx, [OPEN_ASC]
                call print

                jmp .next

        .slopeLevel:
                cmp dl, SLOPE_LVL
                jne .cliffLevel

                lea rcx, [SLOPE_LVL_ASC]
                call print

                lea rcx, [OPEN_ASC]
                call print

                jmp .next

        .cliffLevel:
                cmp dl, CLIFF_LVL
                jne .mountainLevel

                lea rcx, [CLIFF_LVL_ASC]
                call print

                lea rcx, [OPEN_ASC]
                call print

                jmp .next

        .mountainLevel:
                cmp dl, MOUNTAIN_LVL
                jne .ridgeLevel

                lea rcx, [MOUNTAIN_LVL_ASC]
                call print

                lea rcx, [OPEN_ASC]
                call print

                jmp .next

        .ridgeLevel:
                cmp dl, RIDGE_LVL
                jne .summitLevel

                lea rcx, [RIDGE_LVL_ASC]
                call print

                lea rcx, [OPEN_ASC]
                call print

                jmp .next

        .summitLevel:
                cmp dl, SUMMIT_LVL
                jne .peakLevel

                lea rcx, [SUMMIT_LVL_ASC]
                call print

                lea rcx, [OPEN_ASC]
                call print

                jmp .next

        .peakLevel:
                cmp dl, PEAK_LVL
                jne .waterLevel

                lea rcx, [PEAK_LVL_ASC]
                call print

                lea rcx, [OPEN_ASC]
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


displayPlayer:
        sub rsp, 104

        ;loop iterator
        mov qword[rsp+64], 0

        ;get player coords in terms of x and y
        mov rax, [playerTileCoord]
        mov rcx, [tileSize]
        xor rdx, rdx
        div rcx
        ;original x
        mov qword[rsp+72], rdx
        ;original y
        mov qword[rsp+80], rax
        ;Last row we placed something on
        mov qword[rsp+88], -1
        ;Place marker, turned to 1 whenever we place something
        mov qword[rsp+96], 0
        .viewLoop:
                ;check the x distance from the player
                mov rax, qword[rsp+64]
                mov rcx, [tileSize]
                xor rdx, rdx
                div rcx

                mov rcx, qword[rsp+72]
                sub rcx, rdx
                cmp rcx, 0
                jl .negXD
                jmp .noNegXD

                .negXD:
                        neg rcx

                .noNegXD:
                cmp rcx, [viewDistance]
                jg .notInView

                ;check the y distance from the player
                mov rax, qword[rsp+64]
                mov rcx, [tileSize]
                xor rdx, rdx
                div rcx

                mov rcx, qword[rsp+80]
                sub rcx, rax
                cmp rcx, 0
                jl .negYD
                jmp .noNegYD

                .negYD:
                        neg rcx

                .noNegYD:

                cmp rcx, [viewDistance]
                jg .notInView

                ; set the moved marker
                mov qword[rsp+96], 1
                ;Print out the position
                .printElevationColor:
                        mov rcx, qword[rsp+64]
                        mov dl, [currentHeight+rcx]

                                cmp dl, WATER_LVL
                                jne .checkGroundLvl

                                lea rcx, [WATER_LVL_ASC]
                                call print
                                jmp .printObject

                        .checkGroundLvl:
                                cmp dl, GROUND_LVL
                                jne .checkHillLvl

                                lea rcx, [GROUND_LVL_ASC]
                                call print
                                jmp .printObject

                        .checkHillLvl:
                                cmp dl, HILL_LVL
                                jne .checkSlopeLvl

                                ;compare player elevation is equal or above before printing and print wall if it is
                                mov rax, [playerTileCoord]
                                mov cl, [currentHeight+rax]
                                cmp cl, HILL_LVL
                                jl .printWall

                                lea rcx, [HILL_LVL_ASC]
                                call print
                                jmp .printObject

                        .checkSlopeLvl:
                                cmp dl, SLOPE_LVL
                                jne .checkCliffLvl

                                ;compare player elevation is equal or above before printing and print wall if it is
                                mov rax, [playerTileCoord]
                                mov cl, [currentHeight+rax]
                                cmp cl, SLOPE_LVL
                                jl .printWall

                                lea rcx, [SLOPE_LVL_ASC]
                                call print
                                jmp .printObject

                        .checkCliffLvl:
                                cmp dl, CLIFF_LVL
                                jne .checkMountainLvl

                                ;compare player elevation is equal or above before printing and print wall if it is
                                mov rax, [playerTileCoord]
                                mov cl, [currentHeight+rax]
                                cmp cl, CLIFF_LVL
                                jl .printWall

                                lea rcx, [CLIFF_LVL_ASC]
                                call print
                                jmp .printObject

                        .checkMountainLvl:
                                cmp dl, MOUNTAIN_LVL
                                jne .checkRidgeLvl

                                ;compare player elevation is equal or above before printing and print wall if it is
                                mov rax, [playerTileCoord]
                                mov cl, [currentHeight+rax]
                                cmp cl, MOUNTAIN_LVL
                                jl .printWall

                                lea rcx, [MOUNTAIN_LVL_ASC]
                                call print
                                jmp .printObject

                        .checkRidgeLvl:
                                cmp dl, RIDGE_LVL
                                jne .checkSummitLvl

                                ;compare player elevation is equal or above before printing and print wall if it is
                                mov rax, [playerTileCoord]
                                mov cl, [currentHeight+rax]
                                cmp cl, RIDGE_LVL
                                jl .printWall

                                lea rcx, [RIDGE_LVL_ASC]
                                call print
                                jmp .printObject

                        .checkSummitLvl:
                                cmp dl, SUMMIT_LVL
                                jne .checkPeakLvl

                                ;compare player elevation is equal or above before printing and print wall if it is
                                mov rax, [playerTileCoord]
                                mov cl, [currentHeight+rax]
                                cmp cl, SUMMIT_LVL
                                jl .printWall

                                lea rcx, [SUMMIT_LVL_ASC]
                                call print
                                jmp .printObject

                        .checkPeakLvl:
                                cmp dl, PEAK_LVL
                                jne .notInView

                                ;compare player elevation is equal or above before printing and print wall if it is
                                mov rax, [playerTileCoord]
                                mov cl, [currentHeight+rax]
                                cmp cl, PEAK_LVL
                                jl .printWall

                                lea rcx, [PEAK_LVL_ASC]
                                call print
                                jmp .printObject



                .printObject:
                        mov rcx, qword[rsp+64]
                        mov dl, [currentTile+rcx]

                        .checkPlayerTile:
                                cmp dl, PLAYER
                                jne .checkNPCTile

                                lea rcx, [PLAYER_ASC]
                                call print

                                jmp .notInView

                        .checkNPCTile:
                                cmp dl, NPC
                                jne .checkEnemyTile

                                lea rcx, [NPC_ASC]
                                call print

                                jmp .notInView

                        .checkEnemyTile:
                                cmp dl, ENEMY
                                jne .checkTreeTile

                                lea rcx, [ENEMY_ASC]
                                call print

                                jmp .notInView

                        .checkTreeTile:
                                cmp dl, TREE
                                jne .checkOpenTile

                                lea rcx, [TREE_ASC]
                                call print

                                jmp .notInView

                        .checkOpenTile:
                                cmp dl, OPEN
                                jne .checkWaterTile

                                lea rcx, [OPEN_ASC]
                                call print

                                jmp .notInView

                        .checkWaterTile:
                                cmp dl, WATER
                                jne .notInView

                                lea rcx, [WATER_ASC]
                                call print

                                jmp .notInView


                        jmp .notInView

                .printWall:
                        lea rcx, [WALL_ASC]
                        call print


                .notInView:

                ;check to see if we placed anything
                mov rcx, qword[rsp+96]
                cmp rcx, 1
                jne .iterateView

                ;see if the row has changed
                mov rax, qword[rsp+64]
                add rax, 1
                mov rcx, [tileSize]
                xor rdx, rdx
                div rcx

                mov rcx, qword[rsp+88]
                cmp rax, rcx
                je .iterateView
                mov qword[rsp+88], rax
                cmp rcx, -1
                je .iterateView


                lea rcx, [newline]
                call print

                mov qword[rsp+96], 0

                .iterateView:

                mov rcx, qword[rsp+64]
                add rcx, 1
                mov qword[rsp+64], rcx
                cmp rcx, [tileTotal]
                jl .viewLoop

        add rsp, 104
        ret



