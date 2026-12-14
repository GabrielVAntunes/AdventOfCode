# Redid this challenge because i felt that my previous version was overly complicated and probably slower than it could.
# This version is much cleaner and have reduced from ~0.72s to ~0.51s

def isPointValid(x, y, INPUT):
    if (x >= 0 and x < len(INPUT[0]) and y >= 0 and y < len(INPUT)):
        if INPUT[y][x] == '#':
            return 1
    return 0

# Now the getVector Function already apllies the rotation
def getVector(x1, y1, x2, y2):
    return -(y2 - y1), x2 - x1

def getSquare(x1, y1, x2, y2, INPUT):
    vx, vy = getVector(x1, y1, x2, y2)
    return isPointValid(x1 + vx, y1 + vy, INPUT) and isPointValid(x2 + vx, y2 + vy, INPUT)

def searchSquares(x, y, limit, INPUT):
    sum = 0

    for y2 in range(y, limit):
        for x2 in range(x + 1, limit):
            if INPUT[y2][x2] == '#':
                if getSquare(x, y, x2, y2, INPUT):
                    sum += 1
                    # print(">> +1 SQUARE!")

    return sum

INPUT = []

with open('day3Input.txt', 'r') as file:
    for line in file:
        INPUT.append(line.strip())

hor = len(INPUT[0])
vert = len(INPUT)

ans = 0

for y in range(vert - 1):
    for x in range(hor - 1):
        if INPUT[y][x] != '#': continue
        ans += searchSquares(x, y, hor, INPUT)

print(f">> The Program was able to find {ans} Squares!")

# Output:
# ...
# >> INIT: (16, 128)
# >> +1 SQUARE!
# >> INIT: (73, 129)
# >> +1 SQUARE!
# >> The Program was able to find 1794 Squares!

# Answer: 1794