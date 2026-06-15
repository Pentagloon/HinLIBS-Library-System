# HinLIBS

# Team Members - Team 85 - COMP 3004 F25
- Oliver Davey/101231759
- Ethan Boxall/101273680
- Eduard Patlea/101268119
- Nabeel Rouhani/101283351

## 1. Project Overview

HinLIBS is a library information and borrowing system, implemented for the one and only great town of Hintonville
The submission implements a persistent storage system vertical prototype focused on the workflow of a Patron user and a librarian user. 

It allows the Patron (once logged in) to do the following:

- Browse the catalogue
- Borrow items
- Return items
- Place and cancel holds
- View account status (including loans and holds)

It allows the Librarian (once logged in) to do the following:

- Browse the catalogue
- Add items to the catalogue
- Remove items from the catalogue
- Browse Patron accounts
- View patron account details
- Process returns for patrons
- 
## 2. Default Data (In-Memory Startup Data)

The data for this deliverable is stored in memory and created when the application starts (more specifically, the following):

- 20 Catalogue Items:
  - 5 fiction books
  - 5 non-fiction books (with Dewey Decimal numbers)
  - 3 magazines (issue numbers and publication dates)
  - 3 movies (genre and rating)
  - 4 video games (genre and rating)

- 7 Users:
  - 5 patrons
  - 1 librarian
  - 1 system administrator

NOTE: The definition for the Items and Users can be found in ObjectDefs.h and UserDefs.h, respectively.


## 2.1 Default User details

Patrons:
- Patron 1:
    - Username: Patron1
    - Password: Pass1
- Patron 2:
    - Username: Patron2
    - Password: Pass2
- Patron 3:
    - Username: Patron3
    - Password: Pass3
- Patron 4:
    - Username: Patron4
    - Password: Pass4
- Patron 5:
    - Username: Patron5
    - Password: Pass5
    
- Librarian:
    - Username: Librarian1
    - Password: Pass1

- System Admin:
    - Username: SysAdm1
    - Password: Pass1


## 3. User Identification 

- On startup of the program, you are presented with a main window that shows catalogue (and all of its items).
- The Top left corner contains an "Account" Tab, and when clicked, will display an option to Sign im
- User is prompted for a username and password.
- Based on the username and password, the system identifies whether the user is a:
  - Patron
  - Librarian
  - System administrator
- The Appropriate interface is displayed based on the type of user that logged in.

NOTE: For Deliverable 1, Logging in as a patron enables all patron features.
Logging in as a Librarian or System Admin displays a "Coming soon" Placeholder screen (as no functionality for them is required beyond a login)

## 3.1 Patron features

Browse Catalogue
- The main window displays a list of all 20 catalogue items.
- Each row shows corresponds to a single item, displaying the item's:
  - Title
  - Author/Creator
  - Item type (Fiction, Non-Fiction, Magazine, Movie, Video Game)

Borrow Item
- Patrons can open a catalogue item by:
  - Selecting it in the list and clicking the “Open Item” button, or double-clicking the item in the list.
- The item popup (Catalogue Item window) shows item details and provides a "Check Out” button.
- Borrowing rules:
  - Maximum of 3 active loans per patron.
  - Loan period is 14 days from the checkout date (time utils, provided in timeUtils.h, keep track of time).
  - Appropriate error messages are shown (as popups) if:
    - The patron has more then 3 active loans.
    - The item is already checked out.
    - The item is on hold for other patrons.

Return Item
- Patrons can open the Account window by hitting Account->View (top left corner)
- The Account window will display the patron’s current loans.
- From here, the patron can select a loan (by either selecting a loan and hitting "Open" or double-clicking)
- Patron will be prompted with a "Check-in" button; upon selection the item will be returned
- Returning an item:
  - Updates the item status back to Available.
  - Removes the item from the patron’s active loans.

Place Hold
- Holds can only be placed on items that are:
  - Currently checked out, or
  - Already on hold by someone else (checked-out by another patron).
  - If the Item availability does not match the requirements above, an error popup will display and a Patron will be blocked from placing a hold.
- In the Catalogue Item window, the patron can click “Place Hold”.
- The system:
  - Verifies the patron is logged in.
  - Ensures the patron does not already:
    - Have the item checked out, or Have an existing hold on the same item
  - Adds the patron to the item’s hold queue.
  - Displays a confirmation Popup that includes:
    - Hold ID
    - Item for which the hold was placed
    - Date and time the hold was placed
    - Patron's Position in Queue

Cancel Hold
- In the Account window (Account->View, top left corner), the patron can view all of their active holds.
- A hold can be opened (either through selecting "Open" or Double-clicking)
- A detailed popup will appear, where a “Cancel Hold” action is available.
- When a hold is cancelled, the System will:
  - Remove the hold from the queue.
  - Recompute queue positions for remaining patrons.

View Account Status

- The Account window displays:
  - Active loans, with each loan showing the:
    - Item title
    - Due date
    - Days remaining
  - Active holds, with each hold showing the:
    - Item title
    - Queue position
    
## 3.2 Librarian features 

When a user logs in with the librarian credentials, the application shows additional librarian-only functionality. 
Librarian-specific controls are clearly separated from patron controls in the UI.

The Librarian can perform the following actions:


Add Item to Catalogue
- The Librarian can open the "Add Item" interface.
- The interface allows entering:
  - Title
  - Author/Creator (where applicable)
  - Item type (Fiction, Non-Fiction, Magazine, Movie, Video Game)
  - Type-specific fields, such as:
    - Dewey Decimal classification for non-fiction books
    - Issue number and publication date for magazines
    - Genre and rating for movies and video games
- When the Librarian confirms the action:
  - A new row is inserted into the `items` table in `hinlibs.sqlite3`.
  - The new item appears in the main catalogue list and is immediately available.

Remove Item from Catalogue
- The Librarian can select an existing item from the catalogue and choose "Remove Item".
- Before removal, the system checks business rules (e.g., an item currently on loan cannot be removed).
- If removal is allowed:
  - The item is removed from the `items` table in the database.
  - Any associated data is updated accordingly.
  - The item no longer appears in the catalogue list.

Return Item on Behalf of Patron
- The Librarian can process returns for any patron.
- The interface allows the Librarian to:
  - Search for and select a patron account (e.g., by name/username).
  - Display the selected patron’s active loans, including:
    - Item title
    - Checkout date
    - Due date
- The Librarian can select one or more items and perform a "Return" action.

When the Librarian returns an item on behalf of a patron:
- The corresponding loan entry in the `loans` table is updated/closed.
- The item’s status is updated to "Available" in the `items` table.
- The changes are persisted in `hinlibs.sqlite3` and are reflected the next time the system starts.

All librarian operations are performed against the same SQLite database as the patron operations, 
ensuring a consistent, persistent view of catalogue items, loans, and holds.


## 4. Database File Location (Deliverable 2)

- The SQLite database file is named "hinlibs.sqlite3".
- It is included with the submission and placed in the project’s root directory (the same directory as `HinLibs.pro` and this `README`).
- The application opens the database using a relative path, so the TA does not need to change any paths or configuration in Qt Creator.
- As long as the TA:
  - Extracts `team_85_D2.zip` into a directory, and  
  - Opens `HinLibs.pro` from that directory in Qt Creator,  
  the application will find and use `hinlibs.sqlite3` automatically.

# Compilation/Execution Instuctions:
1. Extract the project
    - Extract "team_85_D1.zip" into chosen directory

2. Start Qt Creator from the VM

3. Open the project
   - In Qt Creator, go to File->Open File or Project
   - Navigate to your chosen directory
   - Select the file: "HinLibs.pro"
   - Click Open

4. Build the project
   - Click the hammer icon (or use Build->Build Project HinLibs).

5. Run the application**
   - Click the green Run Arrow button
   - The HinLIBS main window should appear and display the catalogue


