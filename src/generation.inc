generateDebug:

        xor rdi, rdi
        xor rsi, rsi
.loop:
        mov byte[worldMap+rdi], EMPTY
        mov byte[worldMap+rdi+1], LAKE
        mov byte[worldMap+rdi+2], MOUNTAIN
        mov byte[worldMap+rdi+3], HILL
        mov byte[worldMap+rdi+4], FOREST
        mov byte[worldMap+rdi+5], SETTLEMENT
        mov byte[worldMap+rdi+6], ROAD

        mov byte[biomeMap+rdi], sil
        mov byte[biomeMap+rdi+1], sil
        mov byte[biomeMap+rdi+2], sil
        mov byte[biomeMap+rdi+3], sil
        mov byte[biomeMap+rdi+4], sil
        mov byte[biomeMap+rdi+5], sil
        mov byte[biomeMap+rdi+6], sil

        add rsi, 1

        add rdi, qword[worldSize]
        cmp rdi, qword[worldTotal]
        jl .loop


        mov byte[currentTile], WALL
        mov byte[currentTile+1], FLOOR
        mov byte[currentTile+2], FURNITURE
        mov byte[currentTile+3], GRASS
        mov byte[currentTile+4], TREE
        mov byte[currentTile+5], ICE
        mov byte[currentTile+6], MAGMA
        mov byte[currentTile+7], ROCK
        mov byte[currentTile+8], GOLD
        mov byte[currentTile+9], WATER

        ret

generateWorldMap:

        ret

loadWorldMap:

        ret

loadTileSeed:

        ret