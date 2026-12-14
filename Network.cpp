#include "Network.h"
#include <iostream>

// ===================== GIVEN HELPERS (do not change) =====================

// Reads the next line that is not blank.
// Spaces at the start of the line are removed.
// Returns false when the file has no more lines.
bool Network::nextLine(std::ifstream& in, std::string& line) {
    std::string raw;
    while (std::getline(in, raw)) {
        int start = 0;
        while (start < (int)raw.size() && (raw[start] == ' ' || raw[start] == '\t')) {
            start++;
        }
        line = raw.substr(start);
        // Files saved on Windows can end each line with an extra '\r'.
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line = line.substr(0, line.size() - 1);
        }
        if (!line.empty()) {
            return true;
        }
    }
    return false;
}

// Splits a line at its first space.
// splitFirst("FRIENDS Ava Ben", first, rest) gives first = "FRIENDS", rest = "Ava Ben".
// If there is no space, rest is "".
void Network::splitFirst(const std::string& line, std::string& first, std::string& rest) const {
    int space = (int)line.find(' ');
    if (space < 0) {
        first = line;
        rest = "";
        return;
    }
    first = line.substr(0, space);
    rest = line.substr(space + 1);
}

// The vertex number for name, or -1 if name is not in the network.
// Uses count and at, not [], because [] would ADD name if it is missing.
int Network::indexOf(const std::string& name) const {
    if (index_.count(name) == 0) {
        return -1;
    }
    return index_.at(name);
}

// ===================== SETUP =====================

// TODO 6: make people_ an array of MAX_PEOPLE pointers, all nullptr.
// graph_ needs room for MAX_PEOPLE vertices.
Network::Network() : people_(nullptr), graph_(MAX_PEOPLE) {
    people_ = new Person*[MAX_PEOPLE];
    for (int i = 0; i < MAX_PEOPLE; ++i) {
        people_[i] = nullptr;
    }
}

// TODO 7: free every Person and the people_ array.
// (graph_ and index_ clean up after themselves.)
Network::~Network() {
    for (int i = 0; i < MAX_PEOPLE; ++i) {
        delete people_[i];
    }
    delete[] people_;
}

// TODO 8: open the network file and build the network.
//   The file has two kinds of lines:
//     PERSON <name> <bio>     name is one word. bio is the rest of the line.
//     FRIENDS <name> <name>
//   - If the file will not open, print exactly:
//       Error: could not open file <fileName>
//   - For PERSON: if the name is already in the network, print exactly:
//       Error: <name> is listed twice.
//     Otherwise add a vertex, make the Person, and store name -> vertex in index_.
//   - For FRIENDS: if either name is not in the network, print exactly:
//       Error: <name> is not in the network.
//     If the friendship is to yourself or is listed twice, print exactly:
//       Error: bad friendship <name> <name>.
//   - Any other line: print exactly:
//       Error: unknown line: <line>
//   - Return false right after printing any error. Return true at the end.
bool Network::load(const std::string& fileName) {
    std::ifstream input(fileName);
    if (!input.is_open()) {
        std::cout << "Error: could not open file " << fileName << '\n';
        return false;
    }

    std::string line;
    while (nextLine(input, line)) {
        std::string keyword;
        std::string rest;
        splitFirst(line, keyword, rest);

        if (keyword == "PERSON") {
            std::string name;
            std::string bio;
            splitFirst(rest, name, bio);
            if (name.empty()) {
                std::cout << "Error: unknown line: " << line << '\n';
                return false;
            }
            if (indexOf(name) != -1) {
                std::cout << "Error: " << name << "is listed twice" << '\n';
                return false;
            }

            Person* person = new Person(name, bio);

            index_[name] = graph_.numVertices();

            int vertex = graph_.addVertex();
            people_[vertex] = person;
        }

        else if (keyword == "FRIENDS") {
            std::string name1;
            std::string name2;
            splitFirst(rest, name1, name2);
            if (name1.empty() || name2.empty()) {
                std::cout << "Error: unknown line: " << line << '\n';
                return false;
            }
            int vertex1 = indexOf(name1);
            if (vertex1 == -1) {
                std::cout << "Error: " << name1 << " is not in the network." << '\n';
                return false;
            }
            int vertex2 = indexOf(name2);
            if (vertex2 == -1) {
                std::cout << "Error: " << name2 << " is not in the network." << '\n';
                return false;
            }

            if (!graph_.addEdge(vertex1, vertex2)) {
                std::cout << "Error: bad friendship " << name1 << ' ' << name2 << '\n';
                return false;
            }
        }
        else {
            std::cout << "Error: unknown line " << line << '\n';
            return false;
        }
    }
    return true;
}

// ===================== SEARCHING =====================

// TODO 9: breadth-first search from start.
//   When it finishes:
//     dist[v]   is the fewest friendships from start to v, or -1 if v cannot be reached.
//     parent[v] is the vertex BFS came from to reach v, or -1 for start and unreached vertices.
//   - Use Queue<int>. enqueue(new int(v)). Every pointer you dequeue, you delete.
//   - Visit neighbors in the order neighbors() gives them.
void Network::bfs(int start, int* parent, int* dist) const {
    for (int i = 0; i < graph_.numVertices(); ++i) {
        parent[i] = -1;
        dist[i] = -1;
    }
    //if valid start
    if (start < 0 || start >= graph_.numVertices()) {
        return;
    }

    Queue<int> queue;
    queue.enqueue(new int(start));
    dist[start] = 0;

    while (!queue.isEmpty()) {
        int* queued = queue.dequeue();
        int v = *queued;
        delete queued;

        Node<int>* neighbor = graph_.neighbors(v);
        while (neighbor != nullptr) {
            int neighborVertex = *neighbor->data;
            if (dist[neighborVertex] == -1) {
                queue.enqueue(new int(neighborVertex));
                dist[neighborVertex] = dist[v] + 1;
                parent[neighborVertex] = v;
            }
            neighbor = neighbor->next;
        }
    }

}

// TODO 10: print how a and b are connected.
//   - If a name is not in the network, print exactly (check a first):
//       Error: <name> is not in the network.
//   - If a and b are the same person, print exactly:
//       That is the same person.
//   - If there is no path, print exactly:
//       <a> and <b> are not connected.
//   - Otherwise print exactly two lines:
//       Degrees of separation: <d>
//       Path: <a> -> <name> -> ... -> <b>
//   Hint: parent[] walks the path BACKWARD, from b to a.
void Network::degreesOfSeparation(const std::string& a, const std::string& b) const {
    int vertexA = indexOf(a);
    if (vertexA == -1) {
        std::cout << "Error: " << a << " is not in the network." << '\n';
        return;
    }
    int vertexB = indexOf(b);
    if (vertexB == -1) {
        std::cout << "Error: " << b << " is not in the network." << '\n';
        return;
    }

    if (vertexA == vertexB) {
        std::cout << "That is the same person." << '\n';
        return;
    }

    int vertexCount = graph_.numVertices();
    int* parent = new int[vertexCount];
    int* dist = new int[vertexCount];

    bfs(vertexA, parent, dist);

    int distance = dist[vertexB];
    int path[MAX_PEOPLE];
    for (int i = distance; i >= 0; i--) {
        path[i] = vertexB;
        vertexB = parent[vertexB];
    }
    delete[] parent;
    delete[] dist;

    if (distance == -1) {
        std::cout << a << " and " << b << " are not connected." << '\n';
        return;
    }
    std::cout << "Degrees of separation: " << distance << '\n';
    std::cout << "Path: " << people_[path[0]]->getName();
    for (int position = 1; position < distance + 1; ++position) {
        std::cout << " -> " << people_[path[position]]->getName();
    }
    std::cout << '\n';

}

// TODO 11: suggest new friends for name: friends of friends who are not
// already friends with name, and are not name.
//   - If name is not in the network, print exactly:
//       Error: <name> is not in the network.
//   - Otherwise print:
//       Friend suggestions for <name>:
//     then one line per suggestion, in vertex order (the order people appear in the file):
//         <suggestion> (<k> mutual)
//     where k is how many friends they share with name.
//     If there are none, print:
//         (none)
void Network::suggestFriends(const std::string& name) const {
    int vertex = indexOf(name);
    if (vertex == -1) {
        std::cout << "Error: " << name << " is not in the network" << '\n';
        return;
    }
    int mutualCount[MAX_PEOPLE] = {};

    Node<int>* Friend = graph_.neighbors(vertex);
    while (Friend != nullptr) {
        int FriendV = *Friend->data;

        Node<int>* potentialFriend = graph_.neighbors(FriendV);
        while (potentialFriend != nullptr) {
            int potentialsV = *potentialFriend->data;
            ++mutualCount[potentialsV];
            potentialFriend = potentialFriend->next;
        }
        Friend = Friend->next;
    }

    std::cout << "Suggested friends for " << name << ":\n";
    bool isPrinted = false;
    for (int V = 0; V < graph_.numVertices(); ++V) {
        if (V == vertex || mutualCount[V] == 0 || graph_.hasEdge(vertex, V)) {
            continue;
        }
        std::cout << "  " << people_[V]->getName()
                  << " (" << mutualCount[V] << " mutual)\n";
        isPrinted = true;
    }
    if (!isPrinted) {
        std::cout << "  (none)\n";
    }
}

// ===================== GROUPS =====================

// TODO 12: depth-first search. Give v and everyone reachable from v the same groupNumber.
//   - Must be recursive.
//   - group[w] is 0 if w has not been given a group yet.
void Network::markGroup(int v, int* group, int groupNumber) const {
    group[v] = groupNumber;

    Node<int>* neighbor = graph_.neighbors(v);
    while (neighbor != nullptr) {
        int neighborVertex = *neighbor->data;
        if (group[neighborVertex] == 0) {
            markGroup(neighborVertex, group, groupNumber);
        }
        neighbor = neighbor->next;
    }
}

// TODO 13: print every friend group.
//   - Groups are numbered 1, 2, 3, ... Start a new group at the first person,
//     in vertex order, who does not have a group yet.
//   - Print exactly:
//       Friend groups: <count>
//     then one line per group:
//       Group <g> (<size>): <name>, <name>, ...
//     with names in vertex order.
void Network::friendGroups() const {
    int vertexCount = graph_.numVertices();
    int group[MAX_PEOPLE] = {};
    int groupCount = 0;
    int groupSize[MAX_PEOPLE + 1] = {};

    for ( int v = 0; v < vertexCount; ++v) {
        if (group[v] == 0) {
            ++groupCount;
            markGroup(v, group, groupCount);
        }
        ++groupSize[group[v]];
    }

    std::cout << "Friend groups: " << groupCount << '\n';
    for (int groupNumber = 1; groupNumber <= groupCount; ++groupNumber) {
        std::cout << "Group " << groupNumber << " (" << groupSize[groupNumber] << "):";

        bool first = true;
        for (int v = 0; v < vertexCount; ++v) {
            if (group[v] != groupNumber) {
                continue;
            }

            if (!first) {
                std::cout << ", ";
            }
            std::cout << people_[v]->getName();
            first = false;
        }
        std::cout << '\n';
    }
}

// ===================== STATS =====================

// GIVEN. Uses your Graph.
void Network::printStats() const {
    int n = graph_.numVertices();
    std::cout << "People: " << n << std::endl;
    std::cout << "Friendships: " << graph_.numEdges() << std::endl;
    int best = -1;
    for (int v = 0; v < n; v++) {
        if (best == -1 || graph_.degree(v) > graph_.degree(best)) {
            best = v;
        }
    }
    if (best != -1) {
        std::cout << "Most friends: " << *people_[best] << " with " << graph_.degree(best) << std::endl;
    }
    std::cout << "Names in index: " << index_.size() << std::endl;
}

// EXTRA CREDIT. Replace the line below. See the assignment PDF, Section 9.
void Network::hashReport() const {
    std::cout << "Extra credit not done." << std::endl;
}
