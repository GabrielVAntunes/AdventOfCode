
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

# in comparison with the previous challenge, i've just had to remove the "reverse=True"
lowest3Ids = sorted(mostCommonId.keys(), key = lambda item: mostCommonId[item])[0:3]

print(">> The top 3 less frequent ID's:")   
print(lowest3Ids)

password = multiply(lowest3Ids)

print(f">> The Resulting Password is: {password}") 

# Output:
# >> The top 3 less frequent ID's:
# [908, 623, 963]
# >> The Resulting Password is: 544753692

# Answer: 
# 544753692
