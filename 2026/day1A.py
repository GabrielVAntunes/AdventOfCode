
def multiply(list):
    value = list[0]
    for item in list[1:]:
        value *= item

    return value

# testList = [57,57,55,57,76,78,57,45,43,78,43,76,43,78,57,45,57,76,43,43,76]

mostCommonId = {}

file = open('inputDay1A.txt', 'r')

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



