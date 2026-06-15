// ReturnService.h
#ifndef RETURNSERVICE_H
#define RETURNSERVICE_H

#include "LoanRepo.h"
#include "UserRepo.h"
#include "Catalogue.h"
#include "RepoManager.h"

enum class ReturnResult {
    Success,
    NoActiveLoan,              // item has no active loan
    CheckedOutByAnotherPatron, // loan exists but by different patron
    InvalidPatronOrItem,       // bad IDs / inconsistent data
    MarkReturnedFailed         // LoanRepo::markReturned failed
};

class returnService {

public:
    returnService();

    ReturnResult returnItem(int patronId, int itemId);

private:
    Catalogue* catalogue;
    PatronRepo* patrons;
    LoanRepo* loans;
};

#endif // RETURNSERVICE_H
