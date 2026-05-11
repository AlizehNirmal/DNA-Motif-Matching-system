#include <iostream>
#include <string>
#include <unordered_map>
#include <list>

class Node {
public:
    int position;
    Node* next;

    Node(int pos) : position(pos), next(nullptr) {}
};

class LinkedList {
public:
    Node* head;

    LinkedList() : head(nullptr) {}

    void insert(int pos) {
        Node* newNode = new Node(pos);
        newNode->next = head;
        head = newNode;
    }

    void display() {
        Node* current = head;
        while (current != nullptr) {
            std::cout << current->position << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    int count() {
        int count = 0;
        Node* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }

    ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
};

class DNAMatcher {
public:
    static const int d = 256; // Number of characters in the input alphabet
    static const int q = 101; // A prime number

    void search(const std::string& text1, const std::string& text2, int m, int n) {
        int p1 = 0; // Hash value for text1
        int p2 = 0; // Hash value for text2
        int h = 1;  // The value of h would be "pow(d, m-1)%q"
        LinkedList positions;

        for (int i = 0; i < m - 1; i++) {
            h = (h * d) % q;
        }

        for (int i = 0; i < m; i++) {
            p1 = (d * p1 + text1[i]) % q;
            p2 = (d * p2 + text2[i]) % q;
        }

        for (int i = 0; i <= n - m; i++) {
            if (p1 == p2) {
                // Check for characters one by one
                int j;
                for (j = 0; j < m; j++) {
                    if (text1[j] != text2[i + j]) {
                        break;
                    }
                }
                if (j == m) {
                    positions.insert(i); // Store the position of the match
                }
            }

            // Calculate hash value for the next window of text2
            if (i < n - m) {
                p2 = (d * (p2 - text2[i] * h) + text2[i + m]) % q;
                if (p2 < 0) {
                    p2 += q;
                }
            }
        }

        // Output results
        std::cout << "Positions where the motif appears in both sequences: ";
        positions.display();
        std::cout << "Total number of common substrings of length " << m << ": " << positions.count() << std::endl;
    }
};

int main() {
    std::string dna1, dna2;
    int motifLength;

    std::cout << "Enter the first DNA sequence: ";
    std::cin >> dna1;
    std::cout << "Enter the second DNA sequence: ";
    std::cin >> dna2;
    std::cout << "Enter the length of the motif to search for: ";
    std::cin >> motifLength;

    if (motifLength > dna1.length() || motifLength > dna2.length()) {
        std::cout << "Motif length is greater than the length of one of the sequences." << std::endl;
        return 1;
    }

    DNAMatcher matcher;
    matcher.search(dna1, dna2, motifLength, dna2.length());

    return 0;
}