handleInput:
        sub rsp, 40

        cmp [keyIn], E_KEY
        je .openMap

        cmp [keyIn], W_KEY
        je .movePlayerUp

        cmp [keyIn], A_KEY
        je .movePlayerLeft

        cmp [keyIn], S_KEY
        je .movePlayerDown

        cmp [keyIn], D_KEY
        je .movePlayerRight

        jmp .noAction

        .movePlayerUp:

                mov rax, [playerTileCoord]
                mov rcx, [tileSize]
                cmp rax, rcx
                jl .scrollTileUp

                ;check to see if the next spot is open
                sub rax, rcx
                mov dl, [currentTile+rax]
                add rax, rcx
                cmp dl, OPEN
                je .normalUp
                cmp dl, WATER
                je .normalUp
                jmp .noAction

                .normalUp:
                mov [currentTile+rax], OPEN
                sub rax, rcx
                mov [playerTileCoord], rax
                mov byte[currentTile+rax], PLAYER

                jmp .noAction

                ;loop the tile coord and change the world coord
                .scrollTileUp:
                        ;do not scroll if on the edge of the world
                        mov rax, [playerWorldCoord]
                        mov rcx, [worldSize]
                        cmp rax, rcx
                        jl .noAction

                        ;scroll and change tiles
                        sub rax, rcx
                        mov [playerWorldCoord], rax

                        mov rax, [playerTileCoord]
                        mov rcx, [tileTotal]
                        mov rdx, [tileSize]
                        sub rcx, rdx
                        add rax, rcx
                        mov [playerTileCoord], rax

                        mov rcx, [playerWorldCoord]
                        call loadTileSeed

                        mov rcx, [playerTileCoord]
                        mov byte[currentTile+rcx], PLAYER

                        call clearScreen

                        jmp .noAction


        .movePlayerLeft:
                mov rax, [playerTileCoord]
                mov rcx, [tileSize]
                xor rdx, rdx
                div rcx
                cmp rdx, 0
                je .scrollTileLeft

                ;check to see if the next spot is open
                mov rax, [playerTileCoord]
                sub rax, 1
                mov dl, [currentTile+rax]
                cmp dl, OPEN
                je .normalLeft
                cmp dl, WATER
                je .normalLeft
                jmp .noAction

                .normalLeft:
                mov rax, [playerTileCoord]
                mov byte[currentTile+rax], OPEN
                sub rax, 1
                mov [playerTileCoord], rax
                mov byte[currentTile+rax], PLAYER

                jmp .noAction

                .scrollTileLeft:
                        ; do not scroll if on the edge of the world
                        mov rax, [playerWorldCoord]
                        mov rcx, [worldSize]
                        xor rdx, rdx
                        div rcx
                        cmp rdx, 0
                        je .noAction

                        ;scroll and change tiles
                        mov rax, [playerWorldCoord]
                        sub rax, 1
                        mov [playerWorldCoord], rax

                        mov rax, [playerTileCoord]
                        mov rcx, [tileSize]
                        sub rcx, 1
                        add rax, rcx
                        mov [playerTileCoord], rax

                        mov rcx, [playerWorldCoord]
                        call loadTileSeed

                        mov rcx, [playerTileCoord]
                        mov byte[currentTile+rcx], PLAYER

                        call clearScreen

                        jmp .noAction

        .movePlayerDown:
                mov rax, [playerTileCoord]
                mov rcx, [tileTotal]
                mov rdx, [tileSize]
                sub rcx, rdx
                cmp rax, rcx
                jge .scrollTileDown

                ;check to see if the next spot is open
                mov rcx, [tileSize]
                add rax, rcx
                mov dl, [currentTile+rax]
                sub rax, rcx
                cmp dl, OPEN
                je .normalDown
                cmp dl, WATER
                je .normalDown
                jmp .noAction

                .normalDown:
                mov byte[currentTile+rax], OPEN
                add rax, rcx
                mov [playerTileCoord], rax
                mov byte[currentTile+rax], PLAYER

                jmp .noAction

                .scrollTileDown:
                        mov rax, [playerWorldCoord]
                        mov rcx, [worldTotal]
                        mov rdx, [worldSize]
                        sub rcx, rdx
                        cmp rax, rcx
                        jge .noAction

                        ;scroll and change tiles
                        add rax, rdx
                        mov [playerWorldCoord], rax

                        mov rax, [playerTileCoord]
                        mov rcx, [tileTotal]
                        mov rdx, [tileSize]
                        sub rcx, rdx
                        sub rax, rcx
                        mov [playerTileCoord], rax

                        mov rcx, [playerWorldCoord]
                        call loadTileSeed

                        mov rcx, [playerTileCoord]
                        mov byte[currentTile+rcx], PLAYER

                        call clearScreen

                        jmp .noAction


        .movePlayerRight:
                mov rax, [playerTileCoord]
                mov rcx, [tileSize]
                xor rdx, rdx
                div rcx
                mov rcx, [tileSize]
                sub rcx, 1
                cmp rdx, rcx
                je .scrollTileRight

                ;check to see if the next spot is open
                mov rax, [playerTileCoord]
                add rax, 1
                mov dl, [currentTile+rax]
                cmp dl, OPEN
                je .normalRight
                cmp dl, WATER
                je .normalRight
                jmp .noAction

                .normalRight:
                mov rax, [playerTileCoord]
                mov byte[currentTile+rax], OPEN
                add rax, 1
                mov [playerTileCoord], rax
                mov byte[currentTile+rax], PLAYER

                jmp .noAction

                .scrollTileRight:
                        ;if on edge of the map do not scroll
                        mov rax, [playerWorldCoord]
                        mov rcx, [worldSize]
                        xor rdx, rdx
                        div rcx
                        mov rcx, [worldSize]
                        sub rcx, 1
                        cmp rdx, rcx
                        je .noAction

                        ;scroll and change tiles
                        mov rax, [playerWorldCoord]
                        add rax, 1
                        mov [playerWorldCoord], rax

                        mov rax, [playerTileCoord]
                        mov rcx, [tileSize]
                        sub rax, rcx
                        add rax, 1
                        mov [playerTileCoord], rax

                        mov rcx, [playerWorldCoord]
                        call loadTileSeed

                        mov rcx, [playerTileCoord]
                        mov byte[currentTile+rcx], PLAYER

                        call clearScreen

                        jmp .noAction


        .openMap:
                call clearScreen
                call displayWorld

                call clearScreen
                call displayWorld
                lea rcx, [tileMsg1]
                call print
                lea rcx, [input]
                call readInt
                sub rax, 1
                mov r15, rax

                call clearScreen
                call displayWorld
                lea rcx, [tileMsg2]
                call print
                lea rcx, [input]
                call readInt
                sub rax, 1
                mov rdx, rax

                mov rcx, [worldSize]
                imul rdx, rcx
                add rdx, r15
                mov rax, rdx

                mov [playerWorldCoord], rax
                mov rcx, rax
                call loadTileSeed

                call clearScreen

                jmp .noAction


        .noAction:

        add rsp, 40
        ret