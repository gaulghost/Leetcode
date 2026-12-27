class Solution {
  public:
    bool pythagoreanTriplet(vector<int>& arr) {
        // code here solution for this which i can test
        // Compute squares of all elements to handle negative numbers and avoid overflow
        int n = arr.size();
        if (n < 3) return false; // need at least three numbers
        
        vector<long long> sq(n);
        for (int i = 0; i < n; ++i) {
            long long val = arr[i];
            sq[i] = val * val; // store square using 64‑bit integer
        }
        
        // Sort the squares to enable two‑pointer search for a² + b² = c²
        sort(sq.begin(), sq.end());
        
        // For each element considered as c², try to find a² and b²
        for (int i = n - 1; i >= 2; --i) {
            int left = 0;
            int right = i - 1;
            while (left < right) {
                long long sum = sq[left] + sq[right];
                if (sum == sq[i]) {
                    return true; // found a valid Pythagorean triplet
                } else if (sum < sq[i]) {
                    ++left; // increase sum by moving left pointer right
                } else {
                    --right; // decrease sum by moving right pointer left
                }
            }
        }
        return false; // no triplet satisfies a² + b² = c²
    }
};

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna