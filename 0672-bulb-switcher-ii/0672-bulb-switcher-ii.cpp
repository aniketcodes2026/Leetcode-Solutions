class Solution {
public:
    int flipLights(int n, int presses) {
        set<int> st;
        n = min(n, 6);

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            int state = 0;

            for (int i = 0; i < n; i++) {
                int on = 1;

                if (mask & 1) on ^= 1;
                if ((mask & 2) && (i + 1) % 2 == 0) on ^= 1;
                if ((mask & 4) && (i + 1) % 2 == 1) on ^= 1;
                if ((mask & 8) && i % 3 == 0) on ^= 1;

                state |= (on << i);
            }

            st.insert(state);
        }

        return st.size();
    }
};
