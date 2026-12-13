format PE64 console
entry main
use64

section '.code' code readable executable

include 'src/io.inc'
include 'src/seed.inc'

include 'src/tiles.inc'
include 'src/display.inc'

include 'src/generation.inc'
include 'src/player.inc'
include 'src/menu.inc'

main:
        sub rsp, 40

        ;Allow ansi escape sequences:
        mov rcx, -11
        call [GetStdHandle]
        mov rcx, rax
        mov edx, 0x0007
        call [SetConsoleMode]


        lea rcx, [msg]
        call print

        lea rcx, [input]
        call read

        call clearScreen
        call generateWorld
        call clearScreen
        call displayWorld

        lea rcx, [input]
        call read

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
        call displayTile

        lea rcx, [input]
        call read

        call clearScreen

        .adventure:
                call pollKeyboard
                call handleInput
                cmp [specialIn], ESCAPE_KEY
                je .endAdventure

                call clearScreen
                call displayPlayer
                lea rcx, [playerMsg]
                call print

                mov ecx, 100
                call [Sleep]

                jmp .adventure

        .endAdventure:



        ;.gameLoop:
        ;        call mainMenu
        ;        cmp rax, 0
        ;        je .endGame
        ;
        ;        cmp rax, 1
        ;        je .newGame
        ;
        ;        .loadGame:
        ;                call loadWorldMap
        ;                jmp .playLoop
        ;
        ;        .newGame:
        ;                call generateWorldMap
        ;                jmp .playLoop
        ;
        ;        .playLoop:
        ;                lea rcx, [input]
        ;                call read
        ;
        ;                call handleInput
        ;        .playEnd:
        ;.endGame:

        xor rcx, rcx
        call [ExitProcess]
        add rsp, 40
        ret

section '.data' data readable writeable

;~~~~~~~~~~~~~~~~~~~~~~~~
;          IO
;~~~~~~~~~~~~~~~~~~~~~~~~
msg db 'Welcome to Fantascii!', 10, 'Enter anything to begin: ', 10, 0
seedMsg db 'Enter a seed using numbers (like 142567):', 10, 0
genMsg db 'Enter anything to continue generation:', 10, 0
tileMsg1 db 'Enter the X of the tile (1-50) you would like to start on:', 10, 0
tileMsg2 db 'Enter the Y of the tile (1-50) you would like to start on:', 10, 0
continueMsg db 'Enter anything to continue:', 10, 0
playerMsg   db 'Use WASD for movement, E to return to the map, and ESC to exit:', 10, 0

notNum db 'Enter a NUMBER:', 10, 0
input rb 64
numBuff dq 0
bytesRead dq 0

newline db 10, 0
ansiClear db 27, '[2J', 27, '[H', 0

keyIn db 0
specialIn db 0
mouseIn db 0

;~~~~~~~~~~~~~~~~~~~~~~~~
;          MAP
;~~~~~~~~~~~~~~~~~~~~~~~~

;World map is 50x50 tiles also, maybe we save some sort of seed for each tile, that way we can load it at entry, and not have to save all the data
worldMap rb 2500
biomeMap rb 2500
seedMap rq 2500
;0 unkown, 1 player, 2 friendly, 3 hostile
tileState  rb 2500

;Tiles are 50x50
currentTile rb 2500
;Tiles height at each slot, 1: Flat, 2: Hill, 3: Mountain, 4: Peak
currentHeight rb 2500

worldSize dq 50
tileSize dq 50
worldTotal dq 2500
tileTotal dq 2500



;~~~~~~~~~~~~~~~~~~~~~~~~
;      RAND & GEN
;~~~~~~~~~~~~~~~~~~~~~~~~
;WORLD GENERATION
cellNumber     dq 100
;chance for a cell to spread of 100
cellChance     dq 35
mountChance    dq 15
hillChance     dq 5
tickTotal      dq 15

worldSeed      dq 0
worldSeedCount dq 0


;TILE GENERATION
peakNum        dq 15
raiseChance    dq 0
peakList       rq 15
stairChance    dq 5
maxRing        dq 40

treeNum        dq 200

seedCount      dq 0


;~~~~~~~~~~~~~~~~~~~~~~~~
;         TILE
;~~~~~~~~~~~~~~~~~~~~~~~~
include 'src/tileData.inc'

playerWorldCoord dq 0
playerTileCoord  dq 1275
viewDistance     dq 9

section '.idata' import data readable writeable

        dd 0, 0, 0, rva kernel32_name, rva kernel32_table
        dd 0, 0, 0, rva user32_name, rva user32_table
        dd 0, 0, 0, 0, 0

        kernel32_table:
                GetStdHandle dq rva _GetStdHandle
                WriteFile    dq rva _WriteFile
                CreateFileA  dq rva _CreateFileA
                ReadFile     dq rva _ReadFile
                SetConsoleCursorPosition dq rva _SetConsoleCursorPosition
                SetConsoleMode dq rva _SetConsoleMode
                ExitProcess  dq rva _ExitProcess
                Sleep        dq rva _Sleep
                dq 0

        user32_table:
                GetAsyncKeyState dq rva _GetAsyncKeyState
                dq 0

        kernel32_name db 'kernel32.dll', 0
        user32_name db 'user32.dll', 0

        _GetStdHandle             dw 0
                                  db 'GetStdHandle', 0
        _WriteFile                dw 0
                                  db 'WriteFile', 0
        _CreateFileA              dw 0
                                  db 'CreateFileA', 0
        _ReadFile                 dw 0
                                  db 'ReadFile', 0

        _SetConsoleCursorPosition dw 0
                                  db 'SetConsoleCursorPosition', 0
        _SetConsoleMode           dw 0
                                  db 'SetConsoleMode', 0

        _Sleep                    dw 0
                                  db 'Sleep', 0
        _ExitProcess              dw 0
                                  db 'ExitProcess', 0

        _GetAsyncKeyState         dw 0
                                  db 'GetAsyncKeyState', 0