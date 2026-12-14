def checkSquare(x, y, distance, INPUT):

    xx = x + distance
    yy = y + distance

    p1 = INPUT[y][x]
    p2 = INPUT[y][xx]
    p3 = INPUT[yy][x]
    p4 = INPUT[yy][xx]
    if p1 == '#' and p2 == '#' and p3 == '#' and p4 == '#':
        print(f">> Found square on ({x},{y}), ({xx}, {yy})")
        return 1
    return 0

def searchSquares(x, y, hor, INPUT):
    sum = 0
    limit = min((hor - x), (hor - y))
    for distance in range(1, limit):
        sum += checkSquare(x, y, distance, INPUT)
    return sum

INPUT = []

with open('day3Input.txt', 'r') as file:
    for line in file:
        INPUT.append(line.strip())

hor = len(INPUT[0])
vert = len(INPUT)

ans = 0

for x in range(hor - 1):
    for y in range(vert - 1):
        if INPUT[y][x] != '#': continue
        ans += searchSquares(x, y, hor, INPUT)

print(f">> The Program was able to find {ans} Squares!")

# Output:
# ...
# >> Found square on (128,68), (132, 72)
# >> Found square on (130,21), (133, 24)
# >> Found square on (133,122), (136, 125)

# Answer: 352