# 🎵 BeatSphere
### Intelligent Music Playlist and Recommendation System

BeatSphere is a desktop music application prototype developed as a team project. It is C++ based music library, playlist management and recommendation application developed using the Qt Framework. It combines an interactive graphical user interface with the practical implementation of Data Structures and Algorithms to provide an organized platform for exploring music, managing playlists, searching songs and discovering similar tracks.

The project uses a dataset of 509 Bollywood songs and demonstrates the integration of various data structures, searching and sorting algorithms, graph based recommendations and Object Oriented Programming concepts.

---

##  Features

### 1. Music Library and Searching
- Display all available songs with ID, title, artist, album, genre, duration, rating and popularity.
- Search songs by title, artist, genre and album using Linear Search, matching any part of the text.
- Search songs by exact title using Binary Search.
- Show title autocomplete suggestions in a popup using Trie.

### 2. Sorting Algorithms
- **Merge Sort:** Sort songs by title.
- **Counting Sort:** Sort songs by popularity.
- **Radix Sort:** Sort songs by ID.
- **Quick Sort:** Sort playlists by rating.
- **Bucket Sort:** Sort playlists by duration.

### 3. Playlist Management
- Create and manage custom playlists.
- Add and remove songs from playlists.
- Display playlist contents with artist, genre, rating and duration.
- Navigate between current, next and previous songs.
- Toggle playlist repeat mode.
- Maintain playlist data using local file persistence.

### 4. Playback and Queue Management
- Maintain recently played songs using a Stack (shows up to the latest 100).
- Add songs to the up next queue.
- Display upcoming songs.
- Play the next queued song.

### 5. Graph Based Recommendations
- Build a graph representing relationships between songs.
- Calculate song similarity using genre, artist, energy, danceability, and valence.
- Perform Breadth First Search (BFS) and Depth First Search (DFS).
- Recommend top 10 similar songs based on common song attributes.
- Generate playlist based recommendations using average similarity scores.

### 6. Ranking and Analysis
- Display the top 10 songs using Max Heap, with rating, artist and popularity.
- Rank songs using popularity and rating, according to the implemented ranking logic.

---

## Frontend and User Interface

BeatSphere features a graphical desktop interface developed using **Qt 6.5+ and Qt Widgets**.

The application includes five main sections:

| Section | Description |
|---|---|
| Home | Welcome dashboard, music search and popular song collections |
| Music Library | Browse, search, filter and sort songs |
| Playlists | Create, manage and navigate through custom playlists |
| Recommendations | Discover similar songs and playlist based recommendations |
| Top Charts | Explore popular and highly ranked songs |

The interface uses interactive buttons, navigation controls, search fields, tables and custom styling to provide an organized music management experience.

---

## Technologies and Frameworks

- **Programming Language:** C++
- **GUI Framework:** Qt 6.5+
- **UI Components:** Qt Widgets
- **Build System:** CMake 3.19+
- **Core Concepts:** Data Structures and Algorithms
- **Programming Paradigm:** Object-Oriented Programming
- **Data Storage:** CSV Dataset and Local File Persistence
- **Resource Management:** Qt Resource System (QRC)
- **Development Environment:** Qt Creator

---

## Data Structures Implemented

| Data Structure | Application |
|---|---|
| Array | Music library storage |
| Circular Doubly Linked List | Playlist management and navigation |
| Stack | Recently played songs |
| Queue | Up next song management |
| Trie | Autocomplete suggestions |
| Graph | Song relationships and recommendations |
| Max Heap | Top 10 song ranking |

## Algorithms Implemented

**Searching Algorithms**
- Linear Search
- Binary Search
- Trie based Autocomplete

**Sorting Algorithms**
- Merge Sort
- Quick Sort
- Radix Sort
- Bucket Sort
- Counting Sort

**Graph Traversal Algorithms**
- Breadth First Search (BFS)
- Depth First Search (DFS)

**Other Techniques**
- Similarity based song recommendation
- Max Heap operations

---

## Dataset

The project uses a dataset of **509 Bollywood songs** collected from Kaggle.

Each song contains attributes such as:

- Song title
- Artist
- Genre
- Album
- Year
- Duration
- Popularity
- Rating
- Danceability
- Energy

These attributes are utilized for searching, sorting, playlist organization, song ranking and generating music recommendations.

The dataset is included in the project resources for application use.

---

## Application Screenshots

The application consists of five main graphical sections:

### Home Dashboard
<img width="1917" height="1015" alt="Screenshot 2026-12-31 155433" src="https://github.com/user-attachments/assets/db15dd83-aea7-43b2-aea8-d244cbd1924b" />


### Music Library
<img width="1917" height="1016" alt="Screenshot 2026-12-31 155501" src="https://github.com/user-attachments/assets/ddef7a35-6ac1-428b-8dfb-0fc02a18724b" />


### Playlist Management
<img width="1917" height="1017" alt="Screenshot 2027-01-01 180836" src="https://github.com/user-attachments/assets/1705aa9b-d325-4569-8417-135736d1553c" />


### Song Recommendations
<img width="1600" height="797" alt="WhatsApp Image 2027-01-02 at 12 49 40 PM" src="https://github.com/user-attachments/assets/ca4662c7-86fa-437e-af07-2e0c49c0f43b" />


### Top Charts
<img width="1917" height="1017" alt="image" src="https://github.com/user-attachments/assets/c5d2db52-13f7-46e2-a503-3a33a381dff6" />


---

## Project Structure

```text
BeatSphere/
│
├── CMakeLists.txt
├── main.cpp
├── mainwindow.cpp
├── mainwindow.h
├── mainwindow.ui
├── resources.qrc
│
├── song.h
├── musiclibrary.h
├── MYplaylist.h
├── playlistmanager.h
├── recommendationsystem.h
├── maxheap.h
│
├── bollywood_songs_dataset.csv
├── README.md
└── .gitignore
```

---

## Getting Started

### Prerequisites

Make sure the following are installed:

- C++ compiler (GCC, MinGW or MSVC).
- CMake 3.19 or later.
- Qt 6.5 or later.
- Qt Core and Qt Widgets modules.
- Qt Creator (recommended).

### Installation and Setup

**1. Clone the repository**

```bash
git clone https://github.com/dhwaniaggarwal056-hub/BeatSphere.git
```

**2. Navigate to the project directory**

```bash
cd BeatSphere
```

**3. Open the project**

Open `CMakeLists.txt` using Qt Creator.

**4. Configure the project**

Select a compatible Qt 6.5+ kit and configure the CMake build.

**5. Build and run**

Build the project and launch the BeatSphere application from Qt Creator.

---

## Deployment

BeatSphere is structured as a locally executable Qt desktop application.

The project uses CMake for build configuration and includes Qt deployment script generation support.

The deployment configuration can be used to prepare the application and its required Qt dependencies for distribution.

**Potential future deployment enhancements:**
- Package the application into standalone desktop releases.
- Support distribution across multiple operating systems.
- Improve installation and application update mechanisms.
- Explore cloud based services for online music library synchronization.

---

## Team Members and Contributions

BeatSphere was collaboratively developed by three team members as part of a Data Structures project.

### Shatakshi Bhagat
- Music library song display
- Linear Search by song title
- Linear Search by artist
- Linear Search by genre
- Binary Search by exact song title
- Trie based autocomplete
- Merge Sort by song title
- Counting Sort by popularity
- Radix Sort by song ID

### Sonali Gupta
- Adding songs to playlists
- Removing songs from playlists
- Displaying playlist contents
- Playing the current song
- Playing the next song
- Playing the previous song
- Toggling playlist repeat mode
- Recently played songs history using a Stack
- Adding songs to the Up-Next queue
- Displaying the Up-Next queue
- Playing the next queued song

### Dhwani Agarwal
- Quick Sort of playlists by rating
- Bucket Sort of playlists by duration
- Song relationship graph construction
- Breadth First Search (BFS) traversal
- Depth First Search (DFS) traversal
- Similar song recommendations
- Top 10 song ranking using Max Heap
- Median rating analysis

---

## Future Improvements

- Integrate actual audio playback.
- Introduce machine learning based personalized recommendations.
- Expand the music dataset with additional songs and genres.
- Add user authentication and personalized playlists.
- Integrate online music streaming platforms.
- Introduce cloud based playlist synchronization.
- Enhance the graphical interface with additional interactive features.

---

## Project Objective

BeatSphere demonstrates how fundamental and advanced Data Structures can be integrated into a practical music management application.

By combining C++, Qt-based graphical development, playlist management and intelligent song recommendations, the project provides practical experience in software development, algorithm implementation and collaborative programming.

---

**Developed as a Data Structures Lab Project.**
