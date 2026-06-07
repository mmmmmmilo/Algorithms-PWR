#pragma once


using namespace std;

class GraphList;  // Forward declaration

class GraphMatrix {
public:
    int n;
    int **v = nullptr;

    GraphMatrix();                     // Constructor
    ~GraphMatrix();                    // Destructor

    void copyFromList(const GraphList& g);
    void print();

private:
    void allocate();
    void deallocate();
};
