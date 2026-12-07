#include <string>
using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.length();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // 1. Always try placing a bucket to the right first (at i + 1)
                // so it can potentially feed another hamster at i + 2.
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    buckets++;
                    i += 2; // Skip the bucket (i + 1) and the next spot (i + 2)
                } 
                // 2. Otherwise, check if we can place a bucket to the left (at i - 1).
                else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    buckets++;
                } 
                // 3. If neither side is empty, this hamster cannot be fed.
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};
