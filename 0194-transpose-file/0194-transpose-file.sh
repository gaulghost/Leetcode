#!/usr/bin/env bash
# Read from the file file.txt and print its transposed content to stdout.

# Approach:
# - Use awk to store each field in a 2‑dimensional array a[row, col].
# - Track the maximum number of columns (max) and total rows (NR).
# - In the END block, iterate over columns first, then rows, constructing each transposed line.
# Time Complexity: O(N * M) where N = number of rows, M = number of columns.
# Space Complexity: O(N * M) to hold the transposed data in memory.
# The implementation meets the optimal complexity for this problem; any solution must read all N×M entries.

# Testing this

awk '
{
    # Store each field in a[row, col] where row = NR (current line number) and col = field index.
    for (i = 1; i <= NF; i++) {
        a[NR,i] = $i
    }
    # Keep track of the maximum number of columns (all rows have the same number, but we track anyway).
    if (NF > max) max = NF
}
END {
    # For each column, concatenate the fields from all rows separated by a space.
    for (col = 1; col <= max; col++) {
        line = a[1,col]
        for (row = 2; row <= NR; row++) {
            line = line " " a[row,col]
        }
        print line
    }
}
' file.txt

# Synced seamlessly with LeetHub Pro
# Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
# Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna