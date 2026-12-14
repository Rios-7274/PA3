Question 2. The program prints Kai → Luz → Milo → Nia. addEdge inserts each new neighbor at the front, and the Kai–Luz friendship is loaded after Jade–Kai, so BFS queues Luz before Jade. Luz reaches Milo first, and BFS keeps that first parent.

Question 3. BFS moves 1 distance at a time, so the first path it finds uses the fewest friendships. In an example graph with A-B, B-C, C-D, and A-D; and looking for the path from B to D. BFS would find it in one step, while DFS would take 3.

Question 4. degreeOfSeparation takes O(V + E) because the BFS can visit every vertex and every adjacency list. Hash operations are O(1) average. Load is O(P + F) for its names in index work and visiting adjacency list for duplicates. All names hashing to the same bucket brings the worst case time for load, being O(P^2 + FP).

