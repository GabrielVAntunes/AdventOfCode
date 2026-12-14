
def isOutOfBounds(x, y, INPUT):
    return 0 if (x >= 0 and x < len(INPUT[0]) and y >= 0 and y < len(INPUT)) else 1

def rotateVec90(vx, vy):
    return -vy, vx

def getNextPoint(initX, initY, currX, currY, vx, vy, INPUT):
    if isOutOfBounds(currX, currY, INPUT):
        return 0
    if INPUT[currY][currX] == '.':
        return 0
    if (initX == currX) and (initY == currY):
        print(f">> INIT: ({initX}, {initY})")
        print(">> +1 SQUARE!")
        return 1
    vx, vy = rotateVec90(vx, vy)
    return getNextPoint(initX, initY, currX + vx, currY + vy, vx, vy, INPUT)

def getVector(x1, y1, x2, y2):
    return x2 - x1, y2 - y1

def getSquare(x1, y1, x2, y2, INPUT):
    vx, vy = getVector(x1, y1, x2, y2)
    
    if getNextPoint(x1, y1, x2, y2, vx, vy, INPUT):
        return 1
    return 0

def searchSquares(x, y, limit, INPUT):
    sum = 0

    for y2 in range(y, limit):
        for x2 in range(x + 1, limit):
            if INPUT[y2][x2] == '#':
                sum += getSquare(x, y, x2, y2, INPUT)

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