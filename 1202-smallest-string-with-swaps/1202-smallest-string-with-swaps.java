class Solution {
    int[] parent;
    int[] size;

    public String smallestStringWithSwaps(String s, List<List<Integer>> pairs) {
        int n = s.length();

        parent = new int[n];
        size = new int[n];

        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
        }

        Map<Integer, Queue<Character>> map = new HashMap<>();

        for (List<Integer> p : pairs)
            union(p.getFirst(), p.getLast());

        for (int i = 0; i < n; i++)
            map.computeIfAbsent(getParent(i), k -> new PriorityQueue<>()).add(s.charAt(i));

        char[] ans = new char[n];
        for (int i = 0; i < n; i++)
            ans[i] = map.get(getParent(i)).poll();

        return new String(ans);
    }

    public int getParent(int x) {
        return parent[x] = parent[x] == x ? x : getParent(parent[x]);
    }

    public void union(int u, int v) {
        int pu = getParent(u);
        int pv = getParent(v);

        if (pu == pv)
            return;

        if (size[pv] > size[pu]) {
            int t = pu;
            pu = pv;
            pv = t;
        }

        parent[pv] = pu;
        size[pu] += size[pv];
    }
}