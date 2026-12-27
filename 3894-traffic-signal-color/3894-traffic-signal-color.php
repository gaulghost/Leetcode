class Solution {
    /**
     * @param Integer $timer
     * @return String
     */
    function trafficSignal($timer) {
        // Determine the signal based on the given timer value
        if ($timer === 0) {
            return "Green"; // Timer exactly 0 -> Green
        } elseif ($timer === 30) {
            return "Orange"; // Timer exactly 30 -> Orange
        } elseif ($timer > 30 && $timer <= 90) {
            return "Red"; // 30 < timer <= 90 -> Red
        } else {
            return "Invalid"; // Any other value is invalid per problem statement
        }
        // Time Complexity: O(1) - constant number of comparisons
        // Space Complexity: O(1) - only constant extra space used
    }
}

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna