"""
[Advent of Code 2026]

Day 1: Dusty Shed
 
 Take an input of integer IDs and returns the three most common IDs.
 Those three IDs are then multiplied to get code.
"""
import os

FILE_SOURCE = os.path.join(os.path.curdir, "inputs", "day1_input")
def getSortedIDs(filepath = FILE_SOURCE):
    ids = list()



    with open(file = filepath, mode="r", encoding="utf-8") as file:
        for line in file:
            line.strip()
            id = int(line)

            ids.append(id)

    file.close()

    ids.sort(reverse=True)
    return ids

def getMostCommon(ids: list):
    db = dict()
    counted = list()

    for id in ids:
        if id not in db:
            db[id] = 1
        else:
            db[id] += 1

    for k, v in db.items():
        counted.append((v, k))
    counted.sort(reverse=True)

    return counted[0:3]

def getLeastCommon(ids: list):
    db = dict()
    counted = list()

    for id in ids:
        if id not in db:
            db[id] = 1
        else:
            db[id] += 1

    for k, v in db.items():
        counted.append((v, k))
    counted.sort(reverse=False)

    return counted[0:3]


def main():
    option = int(input("Choose an option:\n 1. Most Common\n 2. Least Common\nOption: "))
    
    idList = getSortedIDs()
    
    match option:
        case 1:
            print("Most Common Selected\n")
            mostCommon = getMostCommon(idList)
            a, b, c = mostCommon[0][1], mostCommon[1][1], mostCommon[2][1]
        case 2:
            print("Least Common Selected\n")
            leastCommon = getLeastCommon(idList)
            a, b, c = leastCommon[0][1], leastCommon[1][1], leastCommon[2][1]
        case _:
            pass

    
    print(f"Common IDs: {a} {b} {c}")
    print(f"Code from multiplying: {a * b * c}")


if __name__ == "__main__":
    main()

