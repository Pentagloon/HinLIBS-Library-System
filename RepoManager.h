#ifndef REPOMANAGER_H
#define REPOMANAGER_H
#include <iostream>
#include "HoldRepo.h"
#include "LoanRepo.h"
#include "UserRepo.h"
#include "Catalogue.h"

//This is a singleton design pattern.
//It is intended to streamline the access to repositories throughout the program
class RepoManager {
private:
    static RepoManager* instance;
    HoldRepo& holds;
    LoanRepo& loans;
    PatronRepo& patrons;
    Catalogue& catalogue;
    RepoManager (HoldRepo& h, LoanRepo& l, PatronRepo& p, Catalogue& c) : holds(h), loans(l), patrons(p), catalogue(c) {}

public:
        static void initialize(HoldRepo& h, LoanRepo& l, PatronRepo& p, Catalogue& c){
            if (instance == nullptr)
                instance = new RepoManager(h, l, p, c);
        }

        static RepoManager& getInstance(){
            return *instance;
        }

        HoldRepo& getHoldRepo(){
            return holds;
        }
        LoanRepo& getLoanRepo(){
            return loans;
        }
        PatronRepo& getPatronsRepo(){
            return patrons;
        }
        Catalogue& getCatalogue(){
            return catalogue;
        }
};

#endif // REPOMANAGER_H
