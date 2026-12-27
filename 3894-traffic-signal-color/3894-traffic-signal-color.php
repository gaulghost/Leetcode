class Solution {

    /**
     * @param Integer $timer
     * @return String
     */
    function trafficSignal($timer) {
        // Determine the traffic signal state based on the given timer.
        // According to the problem:
        // - timer == 0  => "Green"
        // - timer == 30 => "Orange"
        // - 30 < timer <= 90 => "Red"
        // Any other value is "Invalid".
        if ($timer === 0) {
            return "Green"; // timer exactly 0
        } elseif ($timer === 30) {
            return "Orange"; // timer exactly 30
        } elseif ($timer > 30 && $timer <= 90) {
            return "Red"; // timer in (30, 90]
        } else {
            return "Invalid"; // does not satisfy any condition
        }
        // Time Complexity: O(1) – constant time checks.
        // Space Complexity: O(1) – only a few variables are used.
        // This solution correctly follows the problem rules and meets the optimal O(1) complexity.
    }
}

// Synced seamlessly with LeetHub Pro
// Pro features: https://bit.ly/leethubpro | Free version: https://bit.ly/leethubv4
// Get it here: https://chromewebstore.google.com/detail/bcilpkkbokcopmabingnndookdogmbna