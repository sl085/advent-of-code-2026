
"""
[Advent of Code 2026]

Day 2: Fulminating Farmland

 Takes an waypoint input program string


"""
import os

FILE_SOURCE = os.path.join(os.path.curdir, "inputs", "day2_input")

# Look-up Table
# Key is current position; Value is list of 
LUT = {
        "r" : (("r", 6), ("o", 1), ("y", 2), ("g", 3), ("b", 4), ("v", 5)),
        "o" : (("r", 5), ("o", 6), ("y", 1), ("g", 2), ("b", 3), ("v", 4)),
        "y" : (("r", 4), ("o", 5), ("y", 6), ("g", 1), ("b", 2), ("v", 3)),
        "g" : (("r", 3), ("o", 4), ("y", 5), ("g", 6), ("b", 1), ("v", 2)),
        "b" : (("r", 2), ("o", 3), ("y", 4), ("g", 5), ("b", 6), ("v", 1)),
        "v" : (("r", 1), ("o", 2), ("y", 3), ("g", 4), ("b", 5), ("v", 6)),
      }

def getDistance(at: str, to: str):

    distMap = LUT[at]
    dist = -1

    for wpt in distMap:
        if to == wpt[0]:
            dist = wpt[1]
            return dist
    return dist

def getDistanceTravelled():
    distance = 0

    curr_waypoint = "r"
    
    with open(file=FILE_SOURCE, mode="r", encoding="utf-8") as file:
        program = file.readline().strip()

        for waypoint in program:
            distance += getDistance(curr_waypoint, waypoint)
            curr_waypoint = waypoint

    file.close()

    print(f"Distance travelled: {distance}")

def precedence(token: str):
    if token == "r":
        return 6
    elif token == "v":
        return 5
    elif token == "b":
        return 4
    elif token == "g":
        return 3
    elif token == "y":
        return 2
    elif token == "o":
        return 1

def sortProgram():

    progTokens = list()
    sortedTokens = list()

    with open(file=FILE_SOURCE, mode="r", encoding="utf-8") as file:
        program = file.readline().strip()

        for waypoint in program:
            progTokens.append(waypoint)
        
        sortedTokens = sorted(progTokens, key=precedence, reverse=True)

    file.close()
    return sortedTokens

def getFartestLength(waypointList: list):
    distance = 0

    curr_waypoint = "r"

    for waypoint in waypointList:
        distance += getDistance(curr_waypoint, waypoint)
        curr_waypoint = waypoint

    print(f"Distance Travelled: {distance}\n")


def main():

    option = int(input("Choose an option:\n 1. Given Program\n 2. Sorted\nOption: "))

    match option:
        case 1:
            # get the distance for unoptimized program
            getDistanceTravelled()
        case 2:
            # get fartest distance to travel
            waypoints = sortProgram()
            getFartestLength(waypoints)
        case _:
            pass

if __name__ == "__main__":
    main()