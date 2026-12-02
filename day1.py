"""
[Advent of Code 2026]

Day 1: Dusty Shed
 
 Take an input of integer IDs and returns the three most common IDs.
 Those three IDs are then multiplied to get code.
"""
FILE_SOURCE = "./input/day1_input"

def getSortedIDs(filepath = FILE_SOURCE):
    ids = []

    with open(file = filepath, mode="r", encoding="utc-8") as file:
        for line in file:
            line.strip()
            id = int(line)

            ids.append(id)

        

