class Solution {
    /**
     * @param Integer $timer
     * @return String
     */
    function trafficSignal($timer) {
        // Your implementation correctly handles all cases:
        // - timer == 0 returns "Green"
        // - timer == 30 returns "Orange"
        // - 30 < timer <= 90 returns "Red"
        // - any other value returns "Invalid"
        // Time Complexity: O(1) – constant time checks.
        // Space Complexity: O(1) – only a few variables are used.
        if ($timer === 0) {
            return "Green"; // timer exactly 0
        } elseif ($timer === 30) {
            return "Orange"; // timer exactly 30
        } elseif ($timer > 30 && $timer <= 90) {
            return "Red"; // timer in (30, 90]
        } else {
            return "Invalid"; // does not satisfy any condition
        }
    }
}

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna