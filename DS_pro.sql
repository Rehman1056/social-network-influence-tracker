create database influence;

USE influence;

CREATE TABLE Users (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(100),
    username VARCHAR(100) UNIQUE,
    password VARCHAR(100),
    role VARCHAR(20),
    followerCount INT DEFAULT 0,   
    followingCount INT DEFAULT 0, 
    postCount INT DEFAULT 0,       
    activityScore FLOAT DEFAULT 0,
    influenceScore FLOAT DEFAULT 0
);

CREATE TABLE Followers (
    id INT PRIMARY KEY AUTO_INCREMENT,
    followerID INT,
    followingID INT,
    followDate DATE DEFAULT (CURRENT_DATE)
);

CREATE TABLE ActivityHistory (     
    id INT PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(100),        
    action VARCHAR(255),         
    time_done TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE Notifications (
    id INT PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(100),        
    message VARCHAR(255),         
    time_sent TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE Posts (
    id INT PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(100),
    content TEXT,
    post_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

INSERT INTO Users (name, username, password, role, followerCount, followingCount, postCount, influenceScore) VALUES
('Admin User', 'admin', 'admin123', 'admin', 10, 5, 20, 85.5),
('Abdul Rehman', 'rehman.77', '1234', 'user', 4, 2, 5, 12.0),
('Sara Ahmed', 'sara_a', 'pass', 'user', 8, 3, 10, 25.5),
('John Doe', 'johndoe', 'pass', 'user', 2, 1, 1, 4.0),
('Aisha', 'aisha99', 'pass', 'user', 15, 10, 30, 45.0),
('Bilal', 'bilal_z', 'pass', 'user', 1, 5, 2, 3.5),
('Zainab', 'zainab_1', 'pass', 'user', 5, 5, 5, 15.0),
('Omar', 'omar_x', 'pass', 'user', 0, 1, 0, 0.0),
('Fatima', 'fatima_f', 'pass', 'user', 20, 2, 50, 75.0),
('Hassan', 'hassan_h', 'pass', 'user', 3, 3, 3, 8.5),
('User 11', 'user11', 'pass', 'user', 2, 2, 2, 5.0),
('User 12', 'user12', 'pass', 'user', 1, 1, 1, 2.5),
('User 13', 'user13', 'pass', 'user', 6, 2, 8, 16.0),
('User 14', 'user14', 'pass', 'user', 7, 4, 12, 21.0),
('User 15', 'user15', 'pass', 'user', 0, 0, 0, 0.0),
('User 16', 'user16', 'pass', 'user', 9, 3, 15, 28.5),
('User 17', 'user17', 'pass', 'user', 11, 6, 18, 35.0),
('User 18', 'user18', 'pass', 'user', 4, 4, 6, 11.5),
('User 19', 'user19', 'pass', 'user', 2, 5, 3, 6.0),
('User 20', 'user20', 'pass', 'user', 14, 8, 22, 42.0),
('User 21', 'user21', 'pass', 'user', 3, 1, 4, 7.5),
('User 22', 'user22', 'pass', 'user', 8, 7, 11, 24.0),
('User 23', 'user23', 'pass', 'user', 5, 2, 7, 14.5),
('User 24', 'user24', 'pass', 'user', 1, 0, 1, 2.0),
('User 25', 'user25', 'pass', 'user', 12, 9, 20, 38.0),
('User 26', 'user26', 'pass', 'user', 2, 3, 2, 5.5),
('User 27', 'user27', 'pass', 'user', 6, 4, 9, 17.5),
('User 28', 'user28', 'pass', 'user', 4, 2, 5, 11.0),
('User 29', 'user29', 'pass', 'user', 10, 5, 14, 29.0),
('User 30', 'user30', 'pass', 'user', 0, 2, 0, 0.0),
('User 31', 'user31', 'pass', 'user', 7, 3, 10, 20.5),
('User 32', 'user32', 'pass', 'user', 3, 4, 6, 9.5),
('User 33', 'user33', 'pass', 'user', 9, 6, 13, 26.5),
('User 34', 'user34', 'pass', 'user', 5, 1, 8, 15.5),
('User 35', 'user35', 'pass', 'user', 11, 8, 19, 34.5),
('User 36', 'user36', 'pass', 'user', 2, 2, 3, 6.5),
('User 37', 'user37', 'pass', 'user', 8, 5, 12, 25.0),
('User 38', 'user38', 'pass', 'user', 4, 3, 7, 12.5),
('User 39', 'user39', 'pass', 'user', 13, 7, 24, 40.5),
('User 40', 'user40', 'pass', 'user', 1, 1, 2, 3.0),
('User 41', 'user41', 'pass', 'user', 6, 4, 9, 18.0),
('User 42', 'user42', 'pass', 'user', 3, 2, 5, 8.0),
('User 43', 'user43', 'pass', 'user', 10, 6, 16, 31.0),
('User 44', 'user44', 'pass', 'user', 5, 3, 8, 16.5),
('User 45', 'user45', 'pass', 'user', 15, 10, 28, 46.5),
('User 46', 'user46', 'pass', 'user', 2, 1, 4, 7.0),
('User 47', 'user47', 'pass', 'user', 7, 5, 11, 22.5),
('User 48', 'user48', 'pass', 'user', 4, 2, 6, 13.0),
('User 49', 'user49', 'pass', 'user', 9, 7, 15, 27.5),
('User 50', 'user50', 'pass', 'user', 0, 0, 0, 0.0);

INSERT INTO Followers (followerID, followingID) VALUES
(2, 3), (2, 5), (3, 5), (3, 9), (4, 2), 
(5, 9), (5, 1), (6, 2), (6, 3), (6, 7),
(7, 5), (7, 9), (8, 2), (10, 3), (10, 5),
(11, 12), (12, 13), (13, 14), (14, 15),
(16, 17), (17, 18), (18, 19), (19, 20),
(21, 2), (22, 5), (23, 9), (24, 1), (25, 3),
(26, 27), (27, 28), (28, 29), (29, 30),
(31, 2), (32, 5), (33, 9), (34, 1), (35, 3),
(36, 37), (37, 38), (38, 39), (39, 40),
(41, 2), (42, 5), (43, 9), (44, 1), (45, 3),
(46, 47), (47, 48), (48, 49), (49, 50),
(1, 2), (1, 3), (1, 5), (1, 9);

INSERT INTO Posts (username, content) VALUES
('admin', 'Welcome to the new Social Influence Network!'),
('rehman.77', 'Just finished debugging my C++ data structures project. Finally!'),
('rehman.77', 'Does anyone know a good tutorial for Red-Black trees?'),
('sara_a', 'Loving the new interface of this app.'),
('johndoe', 'Hello world! This is my first post on this platform.'),
('aisha99', 'Just uploaded a new coding tutorial. Check it out!'),
('bilal_z', 'The weather in Lahore is amazing today.'),
('zainab_1', 'Can anyone help me with my SQL database schema?'),
('fatima_f', 'Happy Friday everyone! Have a great weekend.'),
('user11', 'Testing the post system... 1, 2, 3.'),
('user20', 'Just hit 14 followers! Thanks guys!'),
('user25', 'I think there is a bug in the follower count system.'),
('user31', 'Just got back from a great vacation.'),
('user45', 'Who else is studying for finals right now?'),
('user49', 'C++ pointers are still confusing to me...');

INSERT INTO ActivityHistory (username, action) VALUES
('rehman.77', 'Logged in to the system.'),
('rehman.77', 'Followed @sara_a'),
('rehman.77', 'Created a post: Just finished debugging my C++ data structures project. Finally!'),
('sara_a', 'Updated profile information.'),
('sara_a', 'Followed @aisha99'),
('admin', 'Viewed the top 10 influencers leaderboard.'),
('admin', 'Performed a database backup.'),
('aisha99', 'Created a post: Just uploaded a new coding tutorial. Check it out!'),
('johndoe', 'Registered a new account.'),
('fatima_f', 'Sent a message to @sara_a'),
('user15', 'Logged out of the system.'),
('user22', 'Searched for user: rehman.77'),
('user35', 'Viewed friend suggestions.');

INSERT INTO Notifications (username, message) VALUES
('rehman.77', '🔔 @johndoe started following you!'),
('rehman.77', '📩 Message from @sara_a: Hey Rehman, did you finish the project?'),
('sara_a', '🔔 @rehman.77 started following you!'),
('sara_a', '📩 Message from @fatima_f: Are we still studying tonight?'),
('admin', '⚠️ System Alert: New user @johndoe has registered.'),
('aisha99', '🔔 @sara_a started following you!'),
('aisha99', '🔔 @fatima_f started following you!'),
('bilal_z', '📩 Message from @rehman.77: Check out my new post!'),
('zainab_1', '🔔 @bilal_z started following you!'),
('user12', '📩 Message from @user11: Did you see the new update?'),
('user30', '🔔 @user29 started following you!');


use influence;

select* from Users;

select* from ActivityHistory;

select* from notifications;

select* from Followers;

select* from posts;








