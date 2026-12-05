# Day 03: Foggy Forest
The train comes to a stop in a large, misty forest. The Elves are here for petrichor, and they need the highest quality petrichor possible. The best petrichor comes from natural forests, but the Elves are having trouble remembering whether this part of the forest is natural or artificial.

The local afforestation protocols call for trees in artificial forests to be somewhat evenly spaced, causing them to sometimes appear in predictable arrangements. Even if the forest has been left unattended for a while, these predictable arrangements can sometimes still be detected.

That's where you come in. The Elves hand you a map of all of the trees in the area (your puzzle input).

The map is a grid where each position either contains a tree (#) or just ground (.). Your job is to count the number of times that four trees occur exactly at the four corners of a grid-aligned square.
```
#...#
.....
.....
.....
#...#
```
```
.#..#
.....
.....
.#..#
.....
```
```
.....
.....
.##..
.##..
.....
```
```
#.###
.##.#
##.##
.#.#.
.##.#
```

# Problem 1
## Instructions
Analyze your map of all the trees in the area. How many squares does the map contain?

## My thoughts
- Load from file to a 2d array
- iterate through each tree
    - for each tree, check each possible corner square, going clockwise that fits within the grid

## AI thoughts
- store tree positions in a set (tuples for every tree)
- take a pair of trees on the same row at columns c1 and c2 such that c1 < c2 and d = c2 - c1
- look up the matching row at r + d and check if trees exist at both coordinates
- performance
    - Iterating through each grid space is O((m*n)^2) where m and n are the width and height of the map. Really poor performance
    - Iterating over a map off trees is O(T^2) which is significantly lower 
- Use a flat structure to reduce lookup cost
    - perhaps a set where the coordinate is x << 8 | y


# Problem 2
As you're finishing your analysis, one of the Elves points out that the local afforestation protocols don't actually require that the trees be planted in a grid-aligned way. The resulting squares might be rotated!

Your job is once again to count squares, but now, you'll need to include squares at any rotation. For example, these maps each contain one square:

## Instructions
Analyze your map again. Allowing for rotated squares, how many squares does the map contain?

## My thoughts
- I'm honestly stumped
- perhaps iterate over each tree pair, get a vector + distance to another tree
- rotate the vector 90 degrees then add to both the start and the tree pair and check if they exist

## AI thoughts
- core vector trick
    - Pick any two distinct trees: Treat tree A = (x1, y1) and tree B = (x2, y2) as adjacent corners of a square.
    - Find the edge vector: Compute the signed differences dx = x2 - x1 and dy = y2 - y1.
    - Rotate 90 degrees: Rotating any vector (dx, dy) by 90 degrees on a grid gives (-dy, dx) (or (dy, -dx) in the opposite direction).
    - Project the other two corners: Adding that rotated vector to both A and B gives the exact coordinates of corners C and D