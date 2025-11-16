#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
using namespace std;

struct CardBlock {
    long long lo;
    long long hi;
    string brand;
};


vector<string> card_intervals(int bin_prefix, const vector<string>& raw) 
{
    long long baseRange = static_cast<long long>(bin_prefix) * 10000000000LL;

    vector<CardBlock> blocks;
    for (const string& entry : raw) {
        stringstream ss(entry);
        string left, right, name;

        getline(ss, left, ',');
        getline(ss, right, ',');
        getline(ss, name);

        long long start10 = stoll(left);
        long long end10   = stoll(right);

        CardBlock segment;
        segment.lo = baseRange + start10;
        segment.hi = baseRange + end10;
        segment.brand = name;
        blocks.push_back(segment);
    }

    sort(blocks.begin(), blocks.end(),
         [](const CardBlock& a, const CardBlock& b) {
             return a.lo < b.lo;
         });

 
    long long rangeStart = baseRange;            // BIN0000000000
    long long rangeEnd   = baseRange + 9999999999LL; // BIN9999999999

    blocks.front().lo = rangeStart;

    // -------------------------------------------------
    // Step 4: Fill internal gaps by stretching the
    //         previous block until the next begins.
    // -------------------------------------------------
    for (int i = 0; i < (int)blocks.size() - 1; i++) 
    {
        long long expectedNext = blocks[i + 1].lo;

        if (blocks[i].hi + 1 < expectedNext) {
            blocks[i].hi = expectedNext - 1;
        }
    }

    // Extend final block
    blocks.back().hi = rangeEnd;

    // ---------------------------------------
    // Step 5: Format into the output strings
    // ---------------------------------------
    vector<string> result;
    for (const auto& blk : blocks) {
        result.push_back(
            to_string(blk.lo) + "," +
            to_string(blk.hi) + "," +
            blk.brand
        );
    }

    return result;
}

// -----------------------------------------------------
// MAIN — matches HackerRank style input/output handling
// -----------------------------------------------------
int main() 
{
    int bin;
    cin >> bin;

    int count;
    cin >> count;
    cin.ignore();

    vector<string> inputLines(count);
    for (int i = 0; i < count; i++) {
        getline(cin, inputLines[i]);
    }

    vector<string> output = card_intervals(bin, inputLines);

    for (const string& line : output) {
        cout << line << "\n";
    }

    return 0;
}
