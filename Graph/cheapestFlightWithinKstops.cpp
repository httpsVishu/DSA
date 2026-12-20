class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        //create graph from flights
        vector<pair<int, int>> adj[n];
        for (auto it: flights){
            adj[it[0]].push_back({it[1], it[2]});
        }
        queue<pair<int, pair<int, int>>> q;
        q.push({0, {src, 0}}); //0 stop pe h, src se start and abhi 0 distance h
        vector<int> dist(n, 1e9);
        dist[src] = 0;
        while (!q.empty()){
            //access the node
            auto it = q.front();
            int stops = it.first;
            int node = it.second.first;
            int dis = it.second.second;
            //pop from queue
            q.pop();
            //since its a while, dekho kya stops > k ho gya h, means kabhi bhi ans ni ho skta to continue
            if (stops > k) continue;
            //iterate over neighbours
            for (auto it: adj[node]){
                int adjNode = it.first;
                int edgW = it.second;
                //agar distance kam h and stops adjnode kt ke km h menas better choice
                if (dis + edgW < dist[adjNode] && stops <= k){
                    //update
                    dist[adjNode] = dis + edgW;
                    //push
                    q.push({stops + 1, {adjNode, dis + edgW}});
                }
            }
        }
        //agr dst nhi phoch paye means unreachble
        if (dist[dst] == 1e9) return -1;
        return dist[dst];  // as it stores min dist till dst with atmost k stops
    }
};
//no of stops increase constantly so queue also work
//quue stores {stosp, {node, dis}}
//we give more pirority to stop
//atmost k stops, + 1 me destintion, overall k itself means k +1 s s 0, 1, 2, .., k-1