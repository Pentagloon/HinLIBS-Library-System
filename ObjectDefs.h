//Here we define the object types and their properties
#ifndef OBJECTDEFS_H
#define OBJECTDEFS_H
#include <string>
#include <iostream>
using namespace std;

//General Item class:
class Item {
  
  protected:
    string title;
    string author;
    int itemId;
    bool checkedOut;
    bool onHold;

    Item(std::string t, std::string c) : title(std::move(t)), author(std::move(c)) {}
  
  public:
    virtual ~Item() = default;                
    virtual void getType() const = 0; 
    virtual std::string typeName() const = 0; 
    virtual void print(std::ostream& os) const = 0;
    
    int getItemId() const { return itemId; }
    void setItemId(int id) { itemId = id; }
    const std::string& getTitle() const { return title; }
    bool isCheckedOut() const { return checkedOut; }
    bool isOnHold() const {return onHold;}
    void markCheckedOut() { checkedOut = true; }
    void markAvailable() { checkedOut = false; }
    const std::string& getAuthor() const { return author; }

};

class FictionBook: public Item {
  private:
    string isbn;

  public:
    FictionBook(const string& title, const string& author, const string& isbn) : Item(title, author), isbn(isbn) {checkedOut = false, onHold = false;}
    void getType() const override {cout<<"FictionBook"<<endl;}
    std::string typeName() const override {return "FictionBook";}
    const string& getIsbn() const {return isbn;}
    void print(ostream& os) const override {
      os << " ID: " << getItemId() << "\n Title: " << title << "\n Author: " << author << "\n ISBN: "
        << isbn << "\n Availability Status: " << (isCheckedOut() ? "Checked Out" : "Available");
    }
};

class NonFictionBook: public Item {
  private:
    string isbn;
    string DeweyDecimal;

  public:
    NonFictionBook(const string& title, const string& author, const string& isbn, const string& DeweyDecimal) 
      : Item(title, author), isbn(isbn), DeweyDecimal(DeweyDecimal) { checkedOut = false, onHold = false;}
    void getType() const override {cout<<"NonFictionBook"<<endl;}
    std::string typeName() const override {return "NonFictionBook";}
    const string& getIsbn() const {return isbn;}
    const string& getDeweyDecimal() const {return DeweyDecimal;}
    void print(ostream& os) const override {
      os << " ID: " << getItemId() << "\n Title: " << title << "\n Author: " << author << "\n ISBN: "
        << isbn << "\n Dewey Decimal: " << DeweyDecimal << "\n Availability Status: " << (isCheckedOut() ? "Checked Out" : "Available");
    }
};

class Magazine: public Item {
  private:
    string issueNumber;
    string publicationDate;

  public:  
    Magazine(const string& title, const string& author, const string& issueNumber, const string& publicationDate) 
      : Item(title, author), issueNumber(issueNumber), publicationDate(publicationDate) { checkedOut = false, onHold = false; }
    void getType() const override {cout<<"Magazine"<<endl;}
    std::string typeName() const override {return "Magazine";}
    const string& getIssueNumber() const {return issueNumber;}
    const string& getPublicationDate() const {return publicationDate;}
    void print(ostream& os) const override{
      os << " ID: " << getItemId() << "\n Title: " << title << "\n Author: " << author << "\n Issue Number: "
        << issueNumber << "\n Publication Date: " << publicationDate << "\n Availability Status: " << (isCheckedOut() ? "Checked Out" : "Available");
    }
};

class Movie: public Item {
  private:
    string genre;
    string rating;

  public:
    Movie(const string& title, const string& author, const string& genre, const string& rating) 
      : Item(title, author), genre(genre), rating(rating) { checkedOut = false, onHold = false; }
    void getType() const override {cout<<"Movie"<<endl;}
    std::string typeName() const override {return "Movie";}
    const string& getGenre() const {return genre;}
    const string& getRating() const {return rating;}
    void print(ostream& os) const override {
      os << " ID: " << getItemId() << "\n Title: " << title << "\n Author: " << author << "\n Genre: "
        << genre << "\n Rating: " << rating << "\n Availability Status: "<< (isCheckedOut() ? "Checked Out" : "Available");
    }
};

class VideoGame: public Item {
  private:
    string genre;
    string rating;

  public:
    VideoGame(const string& title, const string& author, const string& genre, const string& rating) 
      : Item(title, author), genre(genre), rating(rating) { checkedOut = false, onHold = false; }
    void getType() const override {cout<<"VideoGame"<<endl;}
    std::string typeName() const override {return "VideoGame";}
    const string& getGenre() const {return genre;}
    const string& getRating() const {return rating;}
    void print(ostream& os) const override {
      os << " ID: " << getItemId() << "\n Title: " << title << "\n Author: " << author << "\n Genre: " << genre
        << "\n Rating: "<<rating << "\n Availability Status: " << (isCheckedOut() ? "Checked Out" : "Available");
    }
};

#endif
