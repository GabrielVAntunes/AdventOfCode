
def multiply(list):
    value = list[0]
    for item in list[1:]:
        value *= item

    return value

mostCommonId = {}

file = open('day1Input.txt', 'r')

for line in file:
    id = int(line.strip())

    if id not in mostCommonId:
        mostCommonId[id] = 1

    else:
        mostCommonId[id] += 1

highest3Ids = sorted(mostCommonId.keys(), key = lambda item: mostCommonId[item], reverse=True)[0:3]

print(">> The top 3 most frequent ID's:")   
print(highest3Ids)

password = multiply(highest3Ids)

print(f">> The Resulting Password is: {password}") 

# Output:
# >> The top 3 most frequent ID's:
# [742, 361, 373]
# >> The Resulting Password is: 99912526

# Answer: 99912526