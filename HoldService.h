#ifndef HOLDSERVICE_H
#define HOLDSERVICE_H

#include "LoanRepo.h"
#include "UserRepo.h"
#include "Catalogue.h"
#include "HoldRepo.h"
#include "RepoManager.h"

enum class HoldResult {
    Success,
    CurrentlyAvailable,
    AlreadyCheckedOut,
    AlreadyHasHold,
    NoHoldOnItem,
    CancelHoldFailed
};

class HoldService {

    public:
        HoldService();
        HoldResult placeHold(int, int); //patronId, itemID
        HoldResult cancelHold(int, int);
        Hold* getHoldForPatronItem(int patronId, int itemId);

    private:
        Catalogue* catalogue;
        PatronRepo* patrons;
        LoanRepo* loans;
        HoldRepo* holds;
};

#endif
