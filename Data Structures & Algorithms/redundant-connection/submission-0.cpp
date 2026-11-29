class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<vector<int>> adj(n + 1);        // plads 0 bruges ikke

        for (int i=0; i<edges.size(); i++)     // en streg ad gangen
        {
            int a=edges[i][0];
            int b=edges[i][1];

            vector<bool> besoegt(n + 1, false);   // ny søgning
            queue<int> koe;
            koe.push(a);                          // starter i a
            besoegt[a] = true;

            while (!koe.empty())
            {
                int node = koe.front();
                koe.pop();

                if (node == b)                    // vi kunne allerede nå b
                {
                    return {a, b};                // denne streg lukker en cirkel
                }

                for (int k=0; k<adj[node].size(); k++)
                {
                    int nabo = adj[node][k];
                    if (besoegt[nabo])
                    {
                        continue;
                    }
                    besoegt[nabo] = true;
                    koe.push(nabo);
                }
            }

            adj[a].push_back(b);                  // b blev ikke fundet,
            adj[b].push_back(a);                  // så læg stregen ind
        }

        return {};
    }
};
