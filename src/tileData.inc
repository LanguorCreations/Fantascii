;Used for terrain map
EMPTY_ASC       db 27, '[0m', '??', 27, '[0m',0
LAKE_ASC        db 27, '[0m', 27, '[48;2;52;67;235m', 27, '[37m', '~~', 27, '[0m', 0
MOUNTAIN_ASC    db 27, '[38;2;255;255;255m', '/\', 27, '[0m', 0
HILL_ASC        db 27, '[38;2;255;255;255m', '^^', 27, '[0m', 0
FLAT_ASC        db '  ', 27, '[0m', 0
FOREST_ASC      db 27, '[32m', '""', 27, '[0m', 0
SETTLEMENT_ASC  db 27, '[38;2;255;255;255m', '<>', 27, '[0m', 0
ROAD_ASC        db 27, '[38;2;252;210;20m', '##', 27, '[0m', 0

;Used for the biome map
PLAIN_ASC       db 27, '[48;2;88;235;52m',   0
FORESTED_ASC    db 27, '[48;2;44;120;26m',   0
TUNDRA_ASC      db 27, '[48;2;52;232;235m',  0
DESERT_ASC      db 27, '[48;2;235;201;52m',  0
MOUNTAINS_ASC   db 27, '[38;2;105;110;115m', 0

;Used for generation
A_CELL_ASC        db 27, '[0m', 27, '[32m', 'AA', 27, '[0m', 0
a_CELL_ASC        db 27, '[0m', 27, '[32m', 'aa', 27, '[0m', 0
B_CELL_ASC        db 27, '[0m', 27, '[91m', 'BB', 27, '[0m', 0
b_CELL_ASC        db 27, '[0m', 27, '[91m', 'bb', 27, '[0m', 0




;Used for tile map
WALL_ASC        db 27, '[38;2;50;50;50m', '##', 27, '[0m',0
TREE_ASC        db 27, '[38;2;102;80;46m',   '()', 27, '[0m', 0
OPEN_ASC        db '  ', 27, '[0m', 0
WATER_ASC       db 27, '[37m', '~~', 27, '[0m', 0
PLAYER_ASC      db 27, '[38;2;0;255;255m', '<>', 27, '[0m', 0
NPC_ASC         db 27, '[38;2;0;0;255m',     '[]', 27, '[0m', 0
ENEMY_ASC       db 27, '[38;2;255;0;0m',     '{}', 27, '[0m', 0

;Used for elevation map
WATER_LVL_ASC       db 27, '[48;2;52;67;235m',   0

GROUND_LVL_ASC      db 27, '[48;2;31;166;72m',   0
HILL_LVL_ASC        db 27, '[48;2;34;177;76m',   0

SLOPE_LVL_ASC       db 27, '[48;2;100;100;100m', 0
CLIFF_LVL_ASC       db 27, '[48;2;160;160;160m', 0
MOUNTAIN_LVL_ASC    db 27, '[48;2;200;200;200m', 0
RIDGE_LVL_ASC       db 27, '[48;2;220;220;220m', 0
SUMMIT_LVL_ASC      db 27, '[48;2;240;240;240m', 0
PEAK_LVL_ASC        db 27, '[48;2;255;255;255m', 0