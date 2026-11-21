format PE64 console
entry main
use64

section '.code' code readable executable

;first include io
include 'src/io.inc'

;then other
include 'src/tiles.inc'
include 'src/generation.inc'
include 'src/display.inc'
include 'src/player.inc'
include 'src/menu.inc'

main:
        sub rsp, 40

        lea rcx, [msg]
        call print

        lea rcx, [input]
        call read

        .gameLoop:
                call mainMenu
                cmp rax, 0
                je .endGame

                cmp rax, 1
                je .newGame

                .loadGame:
                        call loadWorldMap
                        jmp .playLoop

                .newGame:
                        call generateWorldMap
                        jmp .playLoop

                .playLoop:
                        lea rcx, [input]
                        call read

                        call handleInput
                .playEnd:
        .endGame:

        xor rcx, rcx
        call [ExitProcess]
        add rsp, 40
        ret

section '.data' data readable writeable

msg db 'Welcome to Fantascii!', 10, 'Enter anything to begin: ', 10, 0
input rb 64

;World map is 50x50 tiles also, maybe we save some sort of seed for each tile, that way we can load it at entry, and not have to save all the data
worldMap rb 2500
seedMap rq 2500
tileState  rb 2500
;Tiles are 100x100
currentTile rb 10000

playerWorldCoord dq 0
playerTileCoord dw 0

section '.idata' import data readable writeable

        dd 0, 0, 0, rva kernel32_name, rva kernel32_table
        dd 0, 0, 0, 0, 0

        kernel32_table:
                GetStdHandle dq rva _GetStdHandle
                WriteFile    dq rva _WriteFile
                CreateFileA  dq rva _CreateFileA
                ReadFile     dq rva _ReadFile
                ExitProcess  dq rva _ExitProcess
                dq 0

        kernel32_name db 'kernel32.dll', 0

        _GetStdHandle dw 0
                      db 'GetStdHandle', 0
        _WriteFile    dw 0
                      db 'WriteFile', 0
        _CreateFileA  dw 0
                      db 'CreateFileA', 0
        _ReadFile     dw 0
                      db 'ReadFile', 0
        _ExitProcess  dw 0
                      db 'ExitProcess', 0