// Time Complexity: O(MAXV^2) ≈ O(10^6) due to the double loop over possible c and a values (MAXV = 1000).  
// Space Complexity: O(MAXV) for the frequency and square arrays.  
// This meets the constraints (arr size up to 1e5, values ≤ 1000).  
// The approach is efficient for the given limits; an alternative O(n^2 log n) method using sorting exists but is slower for large n.  

class Solution {
public:
    bool pythagoreanTriplet(vector<int>& arr) {
        const int MAXV = 1000;
        int freq[MAXV + 1] = {0};
        for (int x : arr) {
            if (x <= MAXV) freq[x]++; // constraints guarantee this
        }
        // Pre‑compute squares to avoid repeated multiplication
        int sq[MAXV + 1];
        for (int i = 0; i <= MAXV; ++i) sq[i] = i * i;
        // Try every possible c (the hypotenuse)
        for (int c = 1; c <= MAXV; ++c) {
            if (freq[c] == 0) continue;
            int c2 = sq[c];
            // For each a <= c, compute b^2 = c^2 - a^2
            for (int a = 1; a <= c; ++a) {
                if (freq[a] == 0) continue;
                int a2 = sq[a];
                int b2 = c2 - a2;
                if (b2 <= 0) continue;
                int b = (int)std::sqrt(b2);
                if (b > MAXV) continue;
                if (b * b != b2) continue; // b must be integer
                if (freq[b] == 0) continue;
                // Ensure three distinct indices
                // Count how many of a, b, c are the same value
                int same = 0;
                if (a == b) same++;
                if (a == c) same++;
                if (b == c) same++;
                // Need at least (same+1) occurrences of that value
                if (same == 0) {
                    return true;
                } else if (same == 1 && freq[a] > 1) {
                    return true;
                } else if (same == 2 && freq[a] > 2) {
                    return true;
                }
            }
        }
        return false;
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna