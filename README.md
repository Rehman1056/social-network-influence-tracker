# Social Network Influence Tracker

A console-based C++ and MySQL application that models a social network and tracks user influence using custom-built data structures and algorithms.

## Project Overview

Social Network Influence Tracker is a Data Structures project implemented in C++ with a MySQL relational backend (`influence` database). Users can register, log in, follow other users, publish posts, exchange messages, inspect activity history, and view friend recommendations. Administrators can inspect network statistics, influence rankings, and trending predictions powered by custom data structures (Graph, Binary Search Tree, Max Heap, Hash Table, Doubly Linked List, Stack, Circular Queue, and Binary Search).

## Project Purpose

This project demonstrates practical applications of core data structures and algorithms in a database-backed social network simulation, mapping each platform feature to an appropriate structure:

- **Adjacency List Graph (`Graph.h`, `CustomList.h`)**: Models directed follower relationships (`Followers` table).
- **Binary Search Tree (`BST.h`, `InfluenceScore.h`)**: Stores and traverses user influence scores in descending order.
- **Max Heap (`TopInfluencers.h`)**: Extracts the top 10 most influential users.
- **Hash Table (`FriendSuggestion.h`)**: Computes friends-of-friends suggestions in $O(1)$ ID lookup time.
- **Doubly Linked List (`D_Linklist.h`, `ActivitySystem.h`)**: Displays chronological user activity history.
- **Stack (`Stack.h`, `ActivitySystem.h`)**: Supports undoing (deleting) the most recent user activity.
- **Circular Queue (`CircularQueue.h`, `Queue.h`, `NotificationSystem.h`)**: Buffers up to 5 latest inbox notifications.
- **Binary Search (`SearchUser.h`)**: Searches registered users alphabetically by exact name.

## Features

### Authentication (`AuthSystem.h`)
- User registration and login backed by the `Users` table.
- Role-based access routing to either the **Admin Panel** or **User Panel**.

### User Panel
1. **Follow a User** (`FollowUser.h`) — Follow another user, prevent self-follows and duplicate follows, update follower/following counts, log activity, and send a follow notification.
2. **View My Profile** (`ViewProfile.h`) — Display name, username, follower count, following count, post count, and influence score.
3. **Message a Friend** (`MessagingSystem.h`) — View connected users and send messages delivered via the `Notifications` table.
4. **Search User by Name** (`SearchUser.h`) — Load users sorted by name and locate a user via binary search.
5. **View Friend Suggestions** (`FriendSuggestion.h`) — Suggest second-degree connections (friends-of-friends) ranked by mutual friend count using a hash table.
6. **View My Notifications** (`NotificationSystem.h`) — Display up to 5 latest notifications in a circular queue and clear the inbox afterward.
7. **View My Activity History** (`ActivitySystem.h`) — Load and print user actions chronologically using a doubly linked list.
8. **Undo Last Action** (`ActivitySystem.h`) — Pop the most recent action using a stack and delete it from `ActivityHistory`.
9. **View My Influence Score** (`MyInfluenceScore.h`) — Calculate influence score as `(followerCount * 0.4) + (postCount * 0.2)` and update the database.
10. **Manage My Posts** (`PostSystem.h`) — Create new posts (incrementing `postCount` and logging activity) and view previous posts.

### Admin Panel
1. **View All Users** (`ViewAllUsers.h`) — List all registered users with ID, username, follower count, and influence score.
2. **View Top 10 Influential Users** (`TopInfluencers.h`) — Build a Max Heap of all users and extract the top 10.
3. **View Trending User Predictions** (`TrendingPredictions.h`) — Identify users whose predicted velocity `(influenceScore * 1.5) + (postCount * 2.0)` exceeds `90.0`.
4. **View Network Statistics** (`Graph.h`) — Construct an adjacency list graph from the `Followers` table and display user follow connections.
5. **View BST Tree (Influence Scores)** (`InfluenceScore.h`) — Insert users with positive influence scores into a BST and print them in descending order.

## Technologies Used

- **Language:** C++ (using `clang++` on macOS arm64)
- **Database:** MySQL (`influence` schema)
- **Database Connector:** MySQL Connector/C++ (JDBC API: `<mysql_driver.h>`, `<mysql_connection.h>`, `<cppconn/statement.h>`, `<cppconn/resultset.h>`, `<cppconn/exception.h>`, linked with `-lmysqlcppconn`)

## Project Structure

```text
DS project/
├── .gitignore
├── DS_pro.sql                  # Database schema and seed data (50 sample users, followers, posts, activity, notifications)
├── README.md
└── src/
    ├── ActivitySystem.h        # Activity history (Doubly Linked List) & undo (Stack)
    ├── AuthSystem.h            # Login, registration, Admin & User menus
    ├── BST.h                   # Generic Binary Search Tree template
    ├── CircularQueue.h         # Bounded notification queue (max 5 items)
    ├── CustomList.h            # Singly linked list for graph adjacency lists
    ├── D_Linklist.h            # Generic Doubly Linked List template
    ├── DatabaseConnection.h    # MySQL Connector/C++ wrapper
    ├── FollowUser.h            # Follow workflow and notifications
    ├── FriendSuggestion.h      # Hash-table friends-of-friends recommender
    ├── Graph.h                 # Directed follower graph (adjacency list)
    ├── InfluenceScore.h        # BST-sorted influence score viewer
    ├── MessagingSystem.h       # Friend messaging via notifications
    ├── MyInfluenceScore.h      # Personal influence score calculator
    ├── NotificationSystem.h    # Inbox reader and clearer
    ├── PostSystem.h            # Post creation and listing
    ├── Queue.h                 # Generic array-based circular queue template
    ├── SearchUser.h            # Binary search by user full name
    ├── Stack.h                 # Generic array-based stack template
    ├── TopInfluencers.h        # Max Heap top-10 influencer leaderboard
    ├── TrendingPredictions.h   # Trending user velocity predictor
    ├── ViewAllUsers.h          # Admin user directory table
    ├── ViewProfile.h           # Current user profile summary
    └── main.cpp                # Application entry point
```

## Requirements

- **C++ Compiler:** `clang++` or `g++`
- **MySQL Server:** Running locally on `localhost:3306`
- **MySQL Connector/C++:** JDBC headers and `libmysqlcppconn` library (e.g., via Homebrew on macOS: `brew install mysql-connector-c++`)

## Installation Instructions

1. **Set up the MySQL database:**
   Import `DS_pro.sql` into your MySQL server to create the `influence` database, tables, and sample data:
   ```bash
   mysql -u root -p < DS_pro.sql
   ```

2. **Configure database credentials:**
   Update the `db.connect(...)` call in `src/main.cpp` with your local MySQL host, username, password, and database name (`influence`). *(Ensure you do not commit real credentials to version control.)*

3. **Compile the application:**
   On macOS (with Homebrew MySQL Connector/C++, adjust the version/prefix path to match your local installation):
   ```bash
   cd src
   clang++ -std=c++17 main.cpp -o main \
     -I/opt/homebrew/opt/mysql-connector-c++/include/jdbc \
     -L/opt/homebrew/opt/mysql-connector-c++/lib \
     -lmysqlcppconn
   ```
   *(If Homebrew installed a versioned Cellar path such as `9.7.0`, point `-I` and `-L` to your installed connector directory.)*

## How to Run

From inside the `src` directory after compiling:
```bash
./main
```

## Usage Instructions

1. Launch `./main`. On startup, the program connects to the `influence` MySQL database.
2. From the main menu, select:
   - `1` to **Login** with an existing account (e.g., seed accounts in `DS_pro.sql`), or
   - `2` to **Register** a new user account, or
   - `3` to **Exit**.
3. Log in with a `user` role account to access the **User Panel**, or an `admin` role account to access the **Admin Panel**.

## Future Improvements

- Move database credentials out of `src/main.cpp` into environment variables or an untracked local config file.
- Replace concatenated SQL strings with prepared statements (`sql::PreparedStatement`) to prevent SQL injection.
- Hash user passwords instead of storing plaintext passwords in the `Users` table.
- Replace fixed-size arrays (`1000` in `Graph`, `MaxHeap`, `SearchUser`, `FriendSuggestion`) with dynamic sizing.

## Author

- **Abdul Rehman** (`rehman.77` in project seed data)
