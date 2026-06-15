#ifndef HOLD_H
#define HOLD_H

#include "timeUtils.h"
#include <iostream>
using namespace std;

class Hold {

    public:
        Hold(int pId, int itId) : patronId(pId), itemId(itId), placedAt(now_epoch()) {}
        Hold(int hId, int pId, int itId, std::time_t pAt) : holdId(hId), patronId(pId), itemId(itId), placedAt(pAt) {}
        int getHoldId() const { return holdId; }
        void setHoldId(int id) { holdId = id; }
        int getPatronId() const { return patronId; }
        int getItemId() const { return itemId; }
        std::time_t getPlacedAt() const { return placedAt; }

        void printHold() const {
            cout << "Hold ID: " << holdId << ", Patron ID: " << patronId 
                 << ", Item ID: " << itemId << ", Placed: " << ymd(placedAt) << endl;
        }

    private:
        int holdId;
        int patronId;
        int itemId;
        std::time_t placedAt;

};

#endif