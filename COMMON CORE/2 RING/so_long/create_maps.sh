#!/bin/bash

# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    create_maps.sh                                     :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rfurlan- <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/18 16:11:19 by rfurlan-          #+#    #+#              #
#    Updated: 2025/09/18 16:11:19 by rfurlan-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

echo "Creating test maps for so_long..."

# Create maps directory
mkdir -p maps

# MAP 1: Basic (3x3)
echo "Creating maps/basic.ber..."
cat > maps/basic.ber << 'EOF'
111
1PC
1E1
EOF

# MAP 2: Simple (5x5)
echo "Creating maps/simple.ber..."
cat > maps/simple.ber << 'EOF'
11111
1P0C1
10001
1C0E1
11111
EOF

# MAP 3: Medium (8x6)
echo "Creating maps/medium.ber..."
cat > maps/medium.ber << 'EOF'
11111111
1P000001
10110C01
1C000001
100C00E1
11111111
EOF

# MAP 4: Maze (10x8)
echo "Creating maps/maze.ber..."
cat > maps/maze.ber << 'EOF'
1111111111
1P00100C01
1011100101
1000000101
1110111001
1C00000C01
100111E001
1111111111
EOF

# MAP 5: Level 42 (15x10) - SPECIAL!
echo "Creating maps/level_42.ber... (SPECIAL - 42 Format!)"
cat > maps/level_42.ber << 'EOF'
111111111111111
1P000000000C0E1
1011100111100C1
1000100100000C1
1000100111100C1
1000100000100C1
1000100000100C1
1011100111100C1
10000C000000001
111111111111111
EOF

# MAP 6: Large (12x12)
echo "Creating maps/large.ber..."
cat > maps/large.ber << 'EOF'
111111111111
1P0000000001
1011101110C1
1000001000C1
1110101011C1
1000101000C1
1C11111110C1
1000000000C1
1110111110C1
1C00000000C1
1000000000E1
111111111111
EOF

# MAP 7: Complex (16x12)
echo "Creating maps/complex.ber..."
cat > maps/complex.ber << 'EOF'
1111111111111111
1P000011000000C1
1011101110111001
1000001000001001
1111101111101111
1C00000000000C01
1011111111110101
1000000000010101
1111111110010101
1C00000010000C01
100000001000000E1
1111111111111111
EOF

# MAP 8: Snake (20x8)
echo "Creating maps/snake.ber..."
cat > maps/snake.ber << 'EOF'
11111111111111111111
1P000000000000000001
1011111111111111110C1
1C00000000000000000C1
101111111111111111C01
1C0000000000000000001
1011111111111111111E1
11111111111111111111
EOF

# MAP 9: Star (11x11)
echo "Creating maps/star.ber..."
cat > maps/star.ber << 'EOF'
11111111111
10000C00001
1001010010C1
1000111000C1
1C0101010C01
10P10E1010C1
1C0101010C01
1000111000C1
1001010010C1
10000C00001
11111111111
EOF

# MAP 10: Mini Challenge (7x7)
echo "Creating maps/mini_challenge.ber..."
cat > maps/mini_challenge.ber << 'EOF'
1111111
1P0C001
1110101
1C000C1
1011101
100C0E1
1111111
EOF

# Invalid maps for validation testing
echo "Creating invalid maps for validation testing..."

# INVALID MAP 1: No player
cat > maps/invalid_no_player.ber << 'EOF'
11111
10C01
10001
1C0E1
11111
EOF

# INVALID MAP 2: No exit
cat > maps/invalid_no_exit.ber << 'EOF'
11111
1P0C1
10001
1C001
11111
EOF

# INVALID MAP 3: No collectibles
cat > maps/invalid_no_collectibles.ber << 'EOF'
11111
1P001
10001
10E01
11111
EOF

# INVALID MAP 4: Not rectangular
cat > maps/invalid_not_rectangular.ber << 'EOF'
11111
1P0C1
100
1C0E1
11111
EOF

# INVALID MAP 5: No walls on borders
cat > maps/invalid_no_walls.ber << 'EOF'
01110
1P0C1
10001
1C0E1
11111
EOF

echo ""
echo "All maps created successfully!"
echo ""
echo "AVAILABLE MAPS:"
echo "   EASY:"
echo "      ./so_long maps/basic.ber"
echo "      ./so_long maps/simple.ber"
echo ""
echo "   MEDIUM:"
echo "      ./so_long maps/medium.ber"
echo "      ./so_long maps/mini_challenge.ber"
echo ""
echo "   HARD:"
echo "      ./so_long maps/maze.ber"
echo "      ./so_long maps/large.ber"
echo "      ./so_long maps/star.ber"
echo ""
echo "   EXPERT:"
echo "      ./so_long maps/complex.ber"
echo "      ./so_long maps/snake.ber"
echo ""
echo "   SPECIAL:"
echo "      ./so_long maps/level_42.ber  <- 42 FORMAT!"
echo ""
echo "   INVALID (for validation testing):"
echo "      ./so_long maps/invalid_no_player.ber"
echo "      ./so_long maps/invalid_no_exit.ber"
echo "      ./so_long maps/invalid_no_collectibles.ber"
echo "      ./so_long maps/invalid_not_rectangular.ber"
echo "      ./so_long maps/invalid_no_walls.ber"
echo ""
echo "Start with: ./so_long maps/basic.ber"
echo "Special challenge: ./so_long maps/level_42.ber"
