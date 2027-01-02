#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "musiclibrary.h"
#include "maxheap.h"
#include "recommendationsystem.h"
#include "MYplaylist.h"
#include "playlistmanager.h"
#include <algorithm>
#include <vector>
#include <string>
#include <memory>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QStringList>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QStackedWidget>
#include <QComboBox>
#include <QAbstractItemView>
#include <QInputDialog>
#include <QCoreApplication>
#include <QScrollArea>
#include <QFrame>
#include <QCompleter>
#include <QStringListModel>
#include <set>
#include <queue>
#include <stack>
using namespace std;


// ONE ROW OF THE PLAYLIST TABLE (column 0 also stores the song ID)

static void addPlaylistRow(QTableWidget *table, const Song &s)
{
    int row = table->rowCount();
    table->insertRow(row);

    QStringList cells = {
        QString::fromStdString(s.title),
        QString::fromStdString(s.artist),
        QString::fromStdString(s.genre),
        QString::number(s.rating, 'f', 1),
        QString("%1:%2").arg(s.duration / 60)
                        .arg(s.duration % 60, 2, 10, QChar('0'))
    };

    for (int c = 0; c < cells.size(); c++)
        table->setItem(row, c, new QTableWidgetItem(cells[c]));

    table->item(row, 0)->setData(Qt::UserRole, s.id);
}


// CONSTRUCTOR

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow),
    recommendations(lib.getSongs())
{
    ui->setupUi(this);

    QCoreApplication::setOrganizationName("BeatSphere");
    QCoreApplication::setApplicationName("BeatSphere");

    // LOAD DATASET

    string fileName = ":/bollywood_songs_dataset.csv";

    if (!lib.loadDataset(fileName))
    {
        QMessageBox::critical(
            this,
            "Loading Error",
            "Could not load songs from the embedded dataset."
            );
    }

    // LOAD SAVED PLAYLISTS

    PlaylistManager::loadPlaylists(
        playlists,
        lib.getSongs()
        );


    // CENTRAL WIDGET

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    central->setStyleSheet("background-color: #171329;");

    QHBoxLayout *mainLayout = new QHBoxLayout(central);


    // SIDEBAR

    QWidget *sidebar = new QWidget();
    sidebar->setFixedWidth(220);

    sidebar->setStyleSheet(
        "background-color: #211A3A;"
        "border-radius: 15px;"
        );

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);

    QLabel *logo = new QLabel("BeatSphere");

    logo->setStyleSheet(
        "color: #C49BFF;"
        "font-size: 28px;"
        "font-weight: bold;"
        );

    sideLayout->addWidget(logo);

    QPushButton *home = new QPushButton("Home");
    QPushButton *library = new QPushButton("Music Library");
    QPushButton *playlistButton = new QPushButton("Playlists");
    QPushButton *recommend = new QPushButton("Recommendations");
    QPushButton *charts = new QPushButton("Top Charts");

    sideLayout->addWidget(home);
    sideLayout->addWidget(library);
    sideLayout->addWidget(playlistButton);
    sideLayout->addWidget(recommend);
    sideLayout->addWidget(charts);

    sideLayout->addStretch();


    // BUTTON STYLE

    QString buttonStyle =
        "QPushButton {"
        "background-color: #7546E8;"
        "color: white;"
        "padding: 13px;"
        "border-radius: 9px;"
        "font-size: 14px;"
        "text-align: left;"
        "}"
        "QPushButton:hover {"
        "background-color: #E64B9A;"
        "}";

    home->setStyleSheet(buttonStyle);
    library->setStyleSheet(buttonStyle);
    playlistButton->setStyleSheet(buttonStyle);
    recommend->setStyleSheet(buttonStyle);
    charts->setStyleSheet(buttonStyle);


    // PAGE MANAGER

    QStackedWidget *pages = new QStackedWidget();


    // HOME PAGE

    QWidget *homePage = new QWidget();
    QVBoxLayout *homeLayout = new QVBoxLayout(homePage);

    QLabel *heading = new QLabel("Welcome to BeatSphere!");

    heading->setStyleSheet(
        "color: white;"
        "font-size: 32px;"
        "font-weight: bold;"
        );

    QLabel *description = new QLabel("Your Music. Your Universe.");

    description->setStyleSheet(
        "color: #C49BFF;"
        "font-size: 18px;"
        );

    homeLayout->addWidget(heading);
    homeLayout->addWidget(description);


    // HOME SEARCH BAR

    QLineEdit *searchBar = new QLineEdit();

    searchBar->setPlaceholderText(
        "Search songs, artists or albums..."
        );

    searchBar->setStyleSheet(
        "background-color: #30264D;"
        "color: white;"
        "padding: 14px;"
        "border: 2px solid #7546E8;"
        "border-radius: 12px;"
        "font-size: 15px;"
        );

    homeLayout->addWidget(searchBar);


    // HOME SEARCH SUGGESTIONS

    QListWidget *homeSuggestions = new QListWidget();

    homeSuggestions->setMinimumHeight(250);
    homeSuggestions->setMaximumHeight(350);
    homeSuggestions->setFocusPolicy(Qt::NoFocus);
    homeSuggestions->hide();

    homeSuggestions->setStyleSheet(
        "QListWidget {"
        "background-color: #211A3A;"
        "color: white;"
        "border: 1px solid #7546E8;"
        "border-radius: 8px;"
        "font-size: 14px;"
        "padding: 5px;"
        "}"
        "QListWidget::item {"
        "padding: 8px;"
        "}"
        "QListWidget::item:selected {"
        "background-color: #7546E8;"
        "color: white;"
        "}"
        "QListWidget::item:hover {"
        "background-color: #493477;"
        "}"
        );

    homeLayout->addWidget(homeSuggestions);


    // HOME SEARCH FUNCTIONALITY

    connect(
        searchBar,
        &QLineEdit::textChanged,
        this,
        [this, homeSuggestions](const QString &text)
        {
            homeSuggestions->clear();

            QString search = text.trimmed();

            if (search.isEmpty())
            {
                homeSuggestions->hide();
                return;
            }

            QStringList matches;

            for (const Song &s : lib.getSongs())
            {
                QString title = QString::fromStdString(s.title);
                QString artist = QString::fromStdString(s.artist);
                QString album = QString::fromStdString(s.album);

                if (title.contains(search, Qt::CaseInsensitive) ||
                    artist.contains(search, Qt::CaseInsensitive) ||
                    album.contains(search, Qt::CaseInsensitive))
                {
                    matches.append(title + " - " + artist);
                }
            }

            matches.sort(Qt::CaseInsensitive);

            int count = 0;

            for (const QString &song : matches)
            {
                homeSuggestions->addItem(song);

                count++;

                if (count == 10)
                    break;
            }

            homeSuggestions->setVisible(count > 0);
        }
        );


    // HOME BANNER

    QLabel *banner = new QLabel(
        "DISCOVER YOUR NEXT FAVOURITE SONG"
        );

    banner->setMinimumHeight(100);
    banner->setAlignment(Qt::AlignCenter);

    banner->setStyleSheet(
        "background-color: #7546E8;"
        "color: white;"
        "font-size: 23px;"
        "font-weight: bold;"
        "border-radius: 18px;"
        "margin-top: 20px;"
        );

    homeLayout->addWidget(banner);


    // POPULAR BOLLYWOOD HITS

    QLabel *section = new QLabel("Popular Bollywood Hits");

    section->setStyleSheet(
        "color: #FFD166;"
        "font-size: 25px;"
        "font-weight: bold;"
        "margin-top: 15px;"
        );

    homeLayout->addWidget(section);

    QHBoxLayout *songLayout = new QHBoxLayout();

    QStringList songNames = {
        "Top Rated Songs",
        "Trending Hits",
        "Discover Music"
    };

    QStringList colors = {
        "#E64B9A",
        "#20A4D8",
        "#FF9F43"
    };

    for (int i = 0; i < 3; i++)
    {
        QLabel *card = new QLabel(songNames[i]);

        card->setMinimumSize(140, 150);
        card->setAlignment(Qt::AlignCenter);

        card->setStyleSheet(
            "background-color: " + colors[i] + ";"
                                               "color: white;"
                                               "font-size: 18px;"
                                               "font-weight: bold;"
                                               "border-radius: 15px;"
            );

        songLayout->addWidget(card);
    }

    homeLayout->addLayout(songLayout);


    // MADE FOR YOU SECTION

    QLabel *madeForYouHeading = new QLabel("Made For You");

    madeForYouHeading->setStyleSheet(
        "color: #FFD166;"
        "font-size: 25px;"
        "font-weight: bold;"
        "margin-top: 20px;"
        );

    QLabel *madeForYouDescription = new QLabel(
        "Music recommendations based on your playlists."
        );

    madeForYouDescription->setStyleSheet(
        "color: #C49BFF;"
        "font-size: 15px;"
        );

    QComboBox *madeForYouPlaylistChoice = new QComboBox();

    for (const auto &entry : playlists)
    {
        madeForYouPlaylistChoice->addItem(entry.first);
    }

    madeForYouPlaylistChoice->setPlaceholderText(
        "Select a playlist"
        );

    madeForYouPlaylistChoice->setStyleSheet(
        "background-color: #30264D;"
        "color: white;"
        "padding: 10px;"
        "border: 2px solid #7546E8;"
        "border-radius: 8px;"
        );

    QTableWidget *madeForYouTable = new QTableWidget(0, 4);

    madeForYouTable->setHorizontalHeaderLabels({
        "Song",
        "Artist",
        "Genre",
        "Similarity"
    });

    madeForYouTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    madeForYouTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    madeForYouTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #30264D;"
        "color: white;"
        "gridline-color: #7546E8;"
        "font-size: 13px;"
        "}"
        "QHeaderView::section {"
        "background-color: #7546E8;"
        "color: white;"
        "padding: 8px;"
        "font-weight: bold;"
        "}"
        );
    madeForYouTable->setMinimumHeight(400);
    madeForYouTable->setMaximumHeight(450);
    madeForYouTable->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    homeLayout->addWidget(madeForYouHeading);
    homeLayout->addWidget(madeForYouDescription);
    homeLayout->addWidget(madeForYouPlaylistChoice);
    homeLayout->addWidget(madeForYouTable);

    homeLayout->addStretch(1);


    // DISPLAY MADE FOR YOU RECOMMENDATIONS

    auto showMadeForYou =
        [this, madeForYouPlaylistChoice, madeForYouTable]()
    {
        madeForYouTable->setRowCount(0);

        QString playlistName =
            madeForYouPlaylistChoice->currentText();

        auto it = playlists.find(playlistName);

        if (it == playlists.end())
            return;

        vector<Song> selectedSongs =
            it->second->toVector();

        auto results =
            recommendations.getPlaylistRecommendations(selectedSongs);

        for (const auto &result : results)
        {
            int row = madeForYouTable->rowCount();
            madeForYouTable->insertRow(row);

            const Song &song = result.first;
            float score = result.second;

            madeForYouTable->setItem(
                row, 0,
                new QTableWidgetItem(
                    QString::fromStdString(song.title)
                    )
                );

            madeForYouTable->setItem(
                row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(song.artist)
                    )
                );

            madeForYouTable->setItem(
                row, 2,
                new QTableWidgetItem(
                    QString::fromStdString(song.genre)
                    )
                );

            madeForYouTable->setItem(
                row, 3,
                new QTableWidgetItem(
                    QString::number(score * 100, 'f', 1) + "%"
                    )
                );
        }
    };

    connect(
        madeForYouPlaylistChoice,
        &QComboBox::currentTextChanged,
        this,
        showMadeForYou
        );

    if (madeForYouPlaylistChoice->count() > 0)
        showMadeForYou();


    // MUSIC LIBRARY PAGE

    QWidget *libraryPage = new QWidget();
    QVBoxLayout *libraryLayout = new QVBoxLayout(libraryPage);

    QLabel *libraryHeading = new QLabel("Music Library");

    libraryHeading->setStyleSheet(
        "color: white;"
        "font-size: 30px;"
        "font-weight: bold;"
        );

    QLabel *libraryDescription = new QLabel(
        "Explore your collection of songs."
        );

    libraryDescription->setStyleSheet(
        "color: #C49BFF;"
        "font-size: 16px;"
        );

    libraryLayout->addWidget(libraryHeading);
    libraryLayout->addWidget(libraryDescription);


    // SEARCH AND SORT LAYOUT

    QLineEdit *librarySearch = new QLineEdit();

    librarySearch->setPlaceholderText(
        "Search songs, artists, genres or albums..."
        );

    librarySearch->setStyleSheet(
        "background-color: #30264D;"
        "color: white;"
        "padding: 12px;"
        "border: 2px solid #7546E8;"
        "border-radius: 10px;"
        );

    // TRIE AUTOCOMPLETE SUGGESTIONS

    QStringListModel *suggestionModel = new QStringListModel(this);
    QCompleter *completer = new QCompleter(suggestionModel, this);
    completer->setCompletionMode(QCompleter::UnfilteredPopupCompletion);
    librarySearch->setCompleter(completer);

    connect(librarySearch, &QLineEdit::textEdited, this,
            [this, suggestionModel](const QString &text) {
        QStringList names;
        if (!text.trimmed().isEmpty())
        {
            for (const Song &s : lib.autocomplete(text.toStdString()))
                names << QString::fromStdString(s.title);
        }
        names.removeDuplicates();
        suggestionModel->setStringList(names);
    });

    QHBoxLayout *searchSortLayout = new QHBoxLayout();

    searchSortLayout->addWidget(librarySearch);
    // GENRE FILTER

    QComboBox *genreChoice = new QComboBox();

    genreChoice->addItem("All Genres");

    QStringList genres;

    for (const Song &s : lib.getSongs())
    {
        QString genre = QString::fromStdString(s.genre);

        if (!genre.isEmpty() && !genres.contains(genre))
            genres.append(genre);
    }

    genres.sort(Qt::CaseInsensitive);

    genreChoice->addItems(genres);

    genreChoice->setStyleSheet(
        "QComboBox {"
        "background-color: #30264D;"
        "color: white;"
        "padding: 12px;"
        "border: 2px solid #7546E8;"
        "border-radius: 10px;"
        "}"
        "QComboBox QAbstractItemView {"
        "background-color: #211A3A;"
        "color: white;"
        "selection-background-color: #7546E8;"
        "selection-color: white;"
        "}"
        );

    searchSortLayout->addWidget(genreChoice);

    QComboBox *sortChoice = new QComboBox();

    sortChoice->addItems({
        "Sort By",
        "Song Name (A-Z)",
        "Song Name (Z-A)",
        "Rating (High to Low)",
        "Rating (Low to High)",
        "Duration (Short to Long)",
        "Duration (Long to Short)",
        "Popularity (High to Low)",
        "Popularity (Low to High)",
        "Song ID"
    });

    sortChoice->setStyleSheet(
        "QComboBox {"
        "background-color: #30264D;"
        "color: white;"
        "padding: 12px;"
        "border: 2px solid #7546E8;"
        "border-radius: 10px;"
        "}"
        "QComboBox QAbstractItemView {"
        "background-color: #211A3A;"
        "color: white;"
        "selection-background-color: #7546E8;"
        "}"
        );

    searchSortLayout->addWidget(sortChoice);

    libraryLayout->addLayout(searchSortLayout);


    // SONG TABLE

    QTableWidget *songTable = new QTableWidget(0, 8);

    songTable->setHorizontalHeaderLabels({
        "ID",
        "Song",
        "Artist",
        "Album",
        "Genre",
        "Duration",
        "Rating",
        "Popularity"
    });

    songTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    songTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    songTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #30264D;"
        "color: white;"
        "gridline-color: #7546E8;"
        "font-size: 14px;"
        "}"
        "QHeaderView::section {"
        "background-color: #7546E8;"
        "color: white;"
        "padding: 10px;"
        "font-weight: bold;"
        "}"
        );

    libraryLayout->addWidget(songTable);


    // BINARY SEARCH BY EXACT TITLE

    QPushButton *exact = new QPushButton("Find Exact Title (Binary Search)");
    exact->setStyleSheet(buttonStyle);
    libraryLayout->addWidget(exact);

    connect(exact, &QPushButton::clicked, this, [this, librarySearch]() {
        auto found = lib.binarySearchTitle(librarySearch->text().toStdString());
        QMessageBox::information(this, "Binary Search",
            found.empty()
                ? QString("Type the full title in the search box. No exact match.")
                : QString::fromStdString(found[0].title + " - " + found[0].artist));
    });


    // CURRENT SEARCH TEXT

    auto currentSearch = make_shared<QString>("");


    // REFRESH LIBRARY TABLE

    auto refreshLibraryTable =
        [this, songTable, sortChoice, genreChoice,currentSearch]()
    {
        vector<Song> sortedSongs;

        QString choice = sortChoice->currentText();


        // MERGE SORT

        if (choice == "Song Name (A-Z)")
            sortedSongs = lib.sortByTitle(false);

        else if (choice == "Song Name (Z-A)")
            sortedSongs = lib.sortByTitle(true);


        // QUICK SORT

        else if (choice == "Rating (High to Low)")
            sortedSongs = lib.sortByRating(true);

        else if (choice == "Rating (Low to High)")
            sortedSongs = lib.sortByRating(false);


        // BUCKET SORT

        else if (choice == "Duration (Short to Long)")
            sortedSongs = lib.sortByDuration(false);

        else if (choice == "Duration (Long to Short)")
            sortedSongs = lib.sortByDuration(true);


        // COUNTING SORT

        else if (choice == "Popularity (High to Low)")
            sortedSongs = lib.sortByPopularity(true);

        else if (choice == "Popularity (Low to High)")
            sortedSongs = lib.sortByPopularity(false);

        else if (choice == "Song ID")   // RADIX SORT
            sortedSongs = lib.sortByID();

        else
            sortedSongs = lib.getSongs();


        // LINEAR SEARCH: title, artist, genre and album

        set<int> matchedIds;

        if (!currentSearch->isEmpty())
        {
            for (const char *field : {"title", "artist", "genre", "album"})
            {
                for (const Song &found : lib.linearSearch(
                         field, currentSearch->toStdString()))
                    matchedIds.insert(found.id);
            }
        }


        // CLEAR TABLE

        songTable->setRowCount(0);


        // DISPLAY SONGS

        for (const Song &s : sortedSongs)
        {
            int row = songTable->rowCount();
            songTable->insertRow(row);

            QString title = QString::fromStdString(s.title);
            QString artist = QString::fromStdString(s.artist);
            QString album = QString::fromStdString(s.album);

            QString duration = QString("%1:%2")
                                   .arg(s.duration / 60)
                                   .arg(s.duration % 60, 2, 10, QChar('0'));

            QStringList cells = {
                QString::number(s.id),
                title,
                artist,
                album,
                QString::fromStdString(s.genre),
                duration,
                QString::number(s.rating, 'f', 1),
                QString::number(s.popularity)
            };

            for (int c = 0; c < cells.size(); c++)
                songTable->setItem(row, c, new QTableWidgetItem(cells[c]));


            // APPLY SEARCH FILTER

            QString selectedGenre = genreChoice->currentText();

            bool genreMatch =
                selectedGenre == "All Genres" ||
                QString::fromStdString(s.genre).compare(
                    selectedGenre,
                    Qt::CaseInsensitive
                    ) == 0;

            bool searchMatch =
                currentSearch->isEmpty() || matchedIds.count(s.id) > 0;

            bool match = searchMatch && genreMatch;

            songTable->setRowHidden(row, !match);
        }
    };


    // INITIAL TABLE DISPLAY

    refreshLibraryTable();


    // SEARCH FUNCTIONALITY

    connect(
        librarySearch,
        &QLineEdit::textChanged,
        this,
        [refreshLibraryTable, currentSearch](const QString &searchText)
        {
            *currentSearch = searchText.trimmed();
            refreshLibraryTable();
        }
        );


    // SORT FUNCTIONALITY

    connect(
        sortChoice,
        &QComboBox::currentTextChanged,
        this,
        [refreshLibraryTable](const QString &)
        {
            refreshLibraryTable();
        }
        );

    // GENRE FILTER FUNCTIONALITY

    connect(
        genreChoice,
        &QComboBox::currentTextChanged,
        this,
        [refreshLibraryTable](const QString &)
        {
            refreshLibraryTable();
        }
        );
    // PLAYLISTS PAGE

    QWidget *playlistPage = new QWidget();
    QVBoxLayout *playlistLayout = new QVBoxLayout(playlistPage);

    QLabel *playlistHeading = new QLabel("My Playlists");

    playlistHeading->setStyleSheet(
        "color: white;"
        "font-size: 30px;"
        "font-weight: bold;"
        );

    QLabel *playlistDescription = new QLabel(
        "Create your own collections and manage your favourite songs."
        );

    playlistDescription->setStyleSheet(
        "color: #C49BFF;"
        "font-size: 15px;"
        );

    playlistLayout->addWidget(playlistHeading);
    playlistLayout->addWidget(playlistDescription);


    // PLAYLIST SELECTION

    QComboBox *playlistChoice = new QComboBox();

    for (const auto &entry : playlists)
    {
        playlistChoice->addItem(entry.first);
    }

    playlistChoice->setStyleSheet(
        "background-color: #30264D;"
        "color: white;"
        "padding: 10px;"
        );

    playlistLayout->addWidget(playlistChoice);


    // CREATE AND DELETE BUTTONS

    QHBoxLayout *playlistButtons = new QHBoxLayout();

    QPushButton *createPlaylist = new QPushButton("Create Playlist");
    QPushButton *deletePlaylist = new QPushButton("Delete Playlist");

    createPlaylist->setStyleSheet(buttonStyle);
    deletePlaylist->setStyleSheet(buttonStyle);

    playlistButtons->addWidget(createPlaylist);
    playlistButtons->addWidget(deletePlaylist);

    playlistLayout->addLayout(playlistButtons);


    // SONG SELECTION

    QComboBox *playlistSongChoice = new QComboBox();

    for (const Song &s : lib.getSongs())
    {
        playlistSongChoice->addItem(
            QString::fromStdString(s.title + " - " + s.artist),
            s.id
            );
    }

    playlistSongChoice->setStyleSheet(
        "background-color: #30264D;"
        "color: white;"
        "padding: 10px;"
        );

    playlistLayout->addWidget(playlistSongChoice);


    // ADD AND REMOVE SONG BUTTONS

    QHBoxLayout *songButtons = new QHBoxLayout();

    QPushButton *addSong = new QPushButton("Add Song");
    QPushButton *removeSong = new QPushButton("Remove Selected Song");

    addSong->setStyleSheet(buttonStyle);
    removeSong->setStyleSheet(buttonStyle);

    songButtons->addWidget(addSong);
    songButtons->addWidget(removeSong);

    playlistLayout->addLayout(songButtons);


    // PLAYLIST TABLE

    QTableWidget *playlistTable = new QTableWidget(0, 5);

    playlistTable->setHorizontalHeaderLabels({
        "Song",
        "Artist",
        "Genre",
        "Rating",
        "Duration"
    });

    playlistTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    playlistTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    playlistTable->setSelectionMode(
        QAbstractItemView::SingleSelection
        );

    playlistTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    playlistTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #30264D;"
        "color: white;"
        "gridline-color: #7546E8;"
        "font-size: 14px;"
        "}"
        "QHeaderView::section {"
        "background-color: #7546E8;"
        "color: white;"
        "padding: 10px;"
        "font-weight: bold;"
        "}"
        );

    playlistLayout->addWidget(playlistTable);


    // CURRENT SONG LABEL

    QLabel *nowPlaying = new QLabel("Now Playing: None");

    nowPlaying->setStyleSheet(
        "color: #FFD166;"
        "font-size: 16px;"
        "font-weight: bold;"
        );

    playlistLayout->addWidget(nowPlaying);


    // NEXT AND PREVIOUS BUTTONS

    QHBoxLayout *navigationButtons = new QHBoxLayout();

    QPushButton *previousSong = new QPushButton("Previous");
    QPushButton *nextSong = new QPushButton("Next");

    previousSong->setStyleSheet(buttonStyle);
    nextSong->setStyleSheet(buttonStyle);

    navigationButtons->addWidget(previousSong);
    navigationButtons->addWidget(nextSong);

    playlistLayout->addLayout(navigationButtons);


    // UP NEXT (QUEUE) AND RECENTLY PLAYED (STACK)

    auto upNext = make_shared<queue<Song>>();
    auto history = make_shared<stack<Song>>();

    auto songLine = [](const Song &s) {
        return QString::fromStdString(s.title + " - " + s.artist);
    };

    QHBoxLayout *queueButtons = new QHBoxLayout();
    auto makeButton = [queueButtons, buttonStyle](const QString &text) {
        QPushButton *b = new QPushButton(text);
        b->setStyleSheet(buttonStyle);
        queueButtons->addWidget(b);
        return b;
    };
    QPushButton *enqueue = makeButton("Add to Up Next");
    QPushButton *playQueued = makeButton("Play Queued");
    QPushButton *showQueue = makeButton("Show Up Next");
    QPushButton *showHistory = makeButton("Recently Played");
    playlistLayout->addLayout(queueButtons);

    connect(enqueue, &QPushButton::clicked, this,
            [this, playlistSongChoice, upNext]() {
        Song s;
        if (lib.getSongById(playlistSongChoice->currentData().toInt(), s))
            upNext->push(s);
    });

    connect(playQueued, &QPushButton::clicked, this,
            [this, upNext, history, nowPlaying, songLine]() {
        if (upNext->empty()) {
            QMessageBox::information(this, "Up Next", "The queue is empty.");
            return;
        }
        Song s = upNext->front();
        upNext->pop();
        history->push(s);
        nowPlaying->setText("Now Playing: " + songLine(s));
    });

    connect(showQueue, &QPushButton::clicked, this,
            [this, upNext, songLine]() {
        queue<Song> copy = *upNext;
        QStringList lines;
        for (; !copy.empty(); copy.pop()) lines << songLine(copy.front());
        QMessageBox::information(this, "Up Next",
            lines.isEmpty() ? "The queue is empty." : lines.join("\n"));
    });

    connect(showHistory, &QPushButton::clicked, this,
            [this, history, songLine]() {
        stack<Song> copy = *history;
        QStringList lines;
        for (; !copy.empty() && lines.size() < 100; copy.pop())
            lines << songLine(copy.top());
        QMessageBox box(this);
        box.setWindowTitle("Recently Played");
        box.setText(lines.isEmpty()
            ? QString("Nothing played yet.")
            : lines.mid(0, 10).join("\n"));
        if (lines.size() > 10)
            box.setDetailedText(lines.join("\n"));
        box.exec();
    });


    // PLAY CURRENT, REPEAT MODE AND PLAYLIST SORTING

    QHBoxLayout *extraButtons = new QHBoxLayout();
    auto extraButton = [extraButtons, buttonStyle](const QString &text) {
        QPushButton *b = new QPushButton(text);
        b->setStyleSheet(buttonStyle);
        extraButtons->addWidget(b);
        return b;
    };
    QPushButton *playCurrent = extraButton("Play Current");
    QPushButton *repeat = extraButton("Repeat: ON");
    QPushButton *byRating = extraButton("Sort by Rating");
    QPushButton *byDuration = extraButton("Sort by Duration");
    repeat->setCheckable(true);
    repeat->setChecked(true);
    playlistLayout->addLayout(extraButtons);

    connect(repeat, &QPushButton::toggled, this, [repeat](bool on) {
        repeat->setText(on ? "Repeat: ON" : "Repeat: OFF");
    });

    connect(playCurrent, &QPushButton::clicked, this,
            [this, playlistChoice, nowPlaying, history, songLine]() {
        auto it = playlists.find(playlistChoice->currentText());
        Song s;
        if (it == playlists.end() || !it->second->now(s)) return;
        history->push(s);
        nowPlaying->setText("Now Playing: " + songLine(s));
    });

    auto showSorted = [this, playlistChoice, playlistTable](bool duration) {
        auto it = playlists.find(playlistChoice->currentText());
        if (it == playlists.end()) return;
        vector<Song> list = it->second->toVector();
        MusicLibrary::sortList(list, duration);
        playlistTable->setRowCount(0);
        for (const Song &s : list)
            addPlaylistRow(playlistTable, s);
    };
    connect(byRating, &QPushButton::clicked, this,
            [showSorted]() { showSorted(false); });
    connect(byDuration, &QPushButton::clicked, this,
            [showSorted]() { showSorted(true); });


    // REFRESH PLAYLIST TABLE

    auto refreshPlaylist =
        [this, playlistChoice, playlistTable]()
    {
        playlistTable->setRowCount(0);

        QString name = playlistChoice->currentText();

        auto it = playlists.find(name);

        if (it == playlists.end())
            return;

        vector<Song> songs = it->second->toVector();

        for (const Song &s : songs)
            addPlaylistRow(playlistTable, s);
    };


    // SHOW FIRST SAVED PLAYLIST

    refreshPlaylist();


    // CREATE PLAYLIST

    connect(
        createPlaylist,
        &QPushButton::clicked,
        this,
        [this, playlistChoice, refreshPlaylist,
         madeForYouPlaylistChoice]()
        {
            bool ok;

            QString name = QInputDialog::getText(
                this,
                "Create Playlist",
                "Enter playlist name:",
                QLineEdit::Normal,
                "",
                &ok
                );

            name = name.trimmed();

            if (!ok || name.isEmpty())
                return;

            if (playlists.find(name) != playlists.end())
            {
                QMessageBox::warning(
                    this,
                    "Playlist Exists",
                    "A playlist with this name already exists."
                    );

                return;
            }

            playlists[name] = make_unique<Playlist>();

            if (!PlaylistManager::savePlaylists(playlists))
            {
                QMessageBox::warning(
                    this,
                    "Save Error",
                    "Could not save playlists."
                    );
            }

            playlistChoice->addItem(name);
            madeForYouPlaylistChoice->addItem(name);

            playlistChoice->setCurrentText(name);

            refreshPlaylist();
        }
        );


    // DELETE PLAYLIST

    connect(
        deletePlaylist,
        &QPushButton::clicked,
        this,
        [this, playlistChoice, nowPlaying,
         madeForYouPlaylistChoice, showMadeForYou]()
        {
            QString name = playlistChoice->currentText();

            if (name.isEmpty())
                return;

            auto it = playlists.find(name);

            if (it == playlists.end())
                return;

            QMessageBox::StandardButton answer =
                QMessageBox::question(
                    this,
                    "Delete Playlist",
                    "Are you sure you want to delete this playlist?"
                    );

            if (answer != QMessageBox::Yes)
                return;

            playlists.erase(it);

            if (!PlaylistManager::savePlaylists(playlists))
            {
                QMessageBox::warning(
                    this,
                    "Save Error",
                    "Could not save playlist changes."
                    );
            }

            int index = playlistChoice->currentIndex();

            playlistChoice->removeItem(index);

            madeForYouPlaylistChoice->removeItem(
                madeForYouPlaylistChoice->findText(name)
                );

            showMadeForYou();

            nowPlaying->setText("Now Playing: None");
        }
        );


    // ADD SONG TO PLAYLIST

    connect(
        addSong,
        &QPushButton::clicked,
        this,
        [this, playlistChoice, playlistSongChoice,
         refreshPlaylist, showMadeForYou]()
        {
            QString name = playlistChoice->currentText();

            auto it = playlists.find(name);

            if (it == playlists.end())
            {
                QMessageBox::information(
                    this,
                    "Select Playlist",
                    "Please create or select a playlist first."
                    );

                return;
            }

            int songId = playlistSongChoice->currentData().toInt();

            Song song;

            if (!lib.getSongById(songId, song))
                return;

            it->second->add(song);

            if (!PlaylistManager::savePlaylists(playlists))
            {
                QMessageBox::warning(
                    this,
                    "Save Error",
                    "Could not save playlist changes."
                    );
            }

            refreshPlaylist();
            showMadeForYou();
        }
        );


    // REMOVE SELECTED SONG

    connect(
        removeSong,
        &QPushButton::clicked,
        this,
        [this, playlistChoice, playlistTable,
         refreshPlaylist, showMadeForYou]()
        {
            QString name = playlistChoice->currentText();

            auto it = playlists.find(name);

            if (it == playlists.end())
                return;

            int row = playlistTable->currentRow();

            if (row < 0)
            {
                QMessageBox::information(
                    this,
                    "Select Song",
                    "Please select a song to remove."
                    );

                return;
            }

            int songId =
                playlistTable->item(row, 0)->data(Qt::UserRole).toInt();

            it->second->remove(songId);

            if (!PlaylistManager::savePlaylists(playlists))
            {
                QMessageBox::warning(
                    this,
                    "Save Error",
                    "Could not save playlist changes."
                    );
            }

            refreshPlaylist();
            showMadeForYou();
        }
        );


    // SWITCH PLAYLIST

    connect(
        playlistChoice,
        &QComboBox::currentTextChanged,
        this,
        [refreshPlaylist, nowPlaying]()
        {
            refreshPlaylist();
            nowPlaying->setText("Now Playing: None");
        }
        );


    // NEXT SONG

    connect(
        nextSong,
        &QPushButton::clicked,
        this,
        [this, playlistChoice, nowPlaying, history, repeat]()
        {
            auto it = playlists.find(playlistChoice->currentText());

            if (it == playlists.end())
                return;

            Song s;

            it->second->setRepeat(repeat->isChecked());

            if (it->second->next(s))
            {
                history->push(s);
                nowPlaying->setText(
                    "Now Playing: " +
                    QString::fromStdString(s.title) +
                    " - " +
                    QString::fromStdString(s.artist)
                    );
            }
            else
            {
                QMessageBox::information(
                    this,
                    "Playlist",
                    "No song to move to. The playlist is empty or has ended."
                    );
            }
        }
        );


    // PREVIOUS SONG

    connect(
        previousSong,
        &QPushButton::clicked,
        this,
        [this, playlistChoice, nowPlaying, history, repeat]()
        {
            auto it = playlists.find(playlistChoice->currentText());

            if (it == playlists.end())
                return;

            Song s;

            it->second->setRepeat(repeat->isChecked());

            if (it->second->previous(s))
            {
                history->push(s);
                nowPlaying->setText(
                    "Now Playing: " +
                    QString::fromStdString(s.title) +
                    " - " +
                    QString::fromStdString(s.artist)
                    );
            }
            else
            {
                QMessageBox::information(
                    this,
                    "Playlist",
                    "No song to move to. The playlist is empty or has ended."
                    );
            }
        }
        );


    // RECOMMENDATIONS PAGE

    QWidget *recommendPage = new QWidget();
    QVBoxLayout *recommendLayout = new QVBoxLayout(recommendPage);

    QLabel *recommendTitle = new QLabel("Recommended For You");

    recommendTitle->setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: white;"
        );

    QLabel *recommendInfo = new QLabel(
        "Choose a song to discover similar music."
        );

    recommendInfo->setStyleSheet("color: #BBBBBB;");

    QComboBox *songChoice = new QComboBox();
    songChoice->setStyleSheet(
        "QComboBox {"
        "background-color: #211A3A;"
        "color: white;"
        "border: 1px solid #7546E8;"
        "border-radius: 6px;"
        "padding: 8px;"
        "}"
        "QComboBox QAbstractItemView {"
        "background-color: #211A3A;"
        "color: white;"
        "selection-background-color: #7546E8;"
        "selection-color: white;"
        "}"
        );
    for (const Song &s : lib.getSongs())
    {
        songChoice->addItem(
            QString::fromStdString(s.title + " - " + s.artist),
            s.id
            );
    }

    QPushButton *getRecommendations =
        new QPushButton("Get Recommendations");

    getRecommendations->setStyleSheet(buttonStyle);

    QTableWidget *recommendTable = new QTableWidget(0, 4);

    recommendTable->setHorizontalHeaderLabels({
        "Song",
        "Artist",
        "Genre",
        "Similarity"
    });

    recommendTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    recommendTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
        );

    recommendTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #30264D;"
        "color: white;"
        "gridline-color: #7546E8;"
        "font-size: 14px;"
        "}"
        "QHeaderView::section {"
        "background-color: #7546E8;"
        "color: white;"
        "padding: 10px;"
        "font-weight: bold;"
        "}"
        );

    recommendLayout->addWidget(recommendTitle);
    recommendLayout->addWidget(recommendInfo);
    recommendLayout->addWidget(songChoice);
    recommendLayout->addWidget(getRecommendations);
    recommendLayout->addWidget(recommendTable);


    // GET RECOMMENDATIONS

    connect(
        getRecommendations,
        &QPushButton::clicked,
        this,
        [this, songChoice, recommendTable]()
        {
            int songId = songChoice->currentData().toInt();

            vector<pair<Song, float>> results =
                recommendations.getRecommendations(songId);

            recommendTable->setRowCount(0);

            for (const auto &result : results)
            {
                const Song &s = result.first;
                float score = result.second;

                int row = recommendTable->rowCount();
                recommendTable->insertRow(row);

                recommendTable->setItem(
                    row, 0,
                    new QTableWidgetItem(
                        QString::fromStdString(s.title)
                        )
                    );

                recommendTable->setItem(
                    row, 1,
                    new QTableWidgetItem(
                        QString::fromStdString(s.artist)
                        )
                    );

                recommendTable->setItem(
                    row, 2,
                    new QTableWidgetItem(
                        QString::fromStdString(s.genre)
                        )
                    );

                recommendTable->setItem(
                    row, 3,
                    new QTableWidgetItem(
                        QString::number(score * 100, 'f', 1) + "%"
                        )
                    );
            }

            if (results.empty())
            {
                QMessageBox::information(
                    this,
                    "Recommendations",
                    "No recommendations found."
                    );
            }
        }
        );


    // BUILD GRAPH BUTTON

    QPushButton *buildGraphButton = new QPushButton("Build Song Graph");
    buildGraphButton->setStyleSheet(buttonStyle);
    recommendLayout->insertWidget(recommendLayout->count() - 1, buildGraphButton);

    connect(buildGraphButton, &QPushButton::clicked, this, [this]() {
        recommendations.buildGraph();
        QMessageBox::information(this, "Song Graph",
            QString("Song relationship graph created with %1 vertices.")
                .arg(lib.size()));
    });


    // BFS AND DFS BUTTONS

    for (bool depthFirst : {false, true})
    {
        QPushButton *explore = new QPushButton(
            depthFirst ? "Explore Related (DFS)" : "Explore Related (BFS)");
        explore->setStyleSheet(buttonStyle);
        recommendLayout->insertWidget(recommendLayout->count() - 1, explore);

        connect(explore, &QPushButton::clicked, this,
                [this, songChoice, recommendTable, depthFirst]() {
            auto results = recommendations.traverse(
                songChoice->currentData().toInt(), depthFirst);
            recommendTable->setRowCount(0);
            for (const auto &r : results)
            {
                int row = recommendTable->rowCount();
                recommendTable->insertRow(row);
                QStringList cells = {
                    QString::fromStdString(r.first.title),
                    QString::fromStdString(r.first.artist),
                    QString::fromStdString(r.first.genre),
                    QString::number(r.second * 100, 'f', 1) + "%"};
                for (int c = 0; c < 4; c++)
                    recommendTable->setItem(row, c, new QTableWidgetItem(cells[c]));
            }
            if (results.empty())
                QMessageBox::information(this, "Explore", "No connected songs found.");
        });
    }


    // TOP CHARTS PAGE

    QWidget *chartsPage = new QWidget();
    QVBoxLayout *chartsLayout = new QVBoxLayout(chartsPage);

    QLabel *chartsHeading = new QLabel("Top Charts");

    chartsHeading->setStyleSheet(
        "color: white;"
        "font-size: 30px;"
        "font-weight: bold;"
        );

    QLabel *chartsDescription = new QLabel(
        "Our top 10 songs, ranked using Max Heap."
        );

    chartsDescription->setStyleSheet(
        "color: #C49BFF;"
        "font-size: 16px;"
        );

    chartsLayout->addWidget(chartsHeading);
    chartsLayout->addWidget(chartsDescription);


    // APPLY MAX HEAP

    MaxHeap topHeap;

    for (const Song &s : lib.getSongs())
    {
        topHeap.insert(s);
    }


    // DISPLAY TOP 10

    QTableWidget *chartsTable = new QTableWidget(0, 5);

    chartsTable->setHorizontalHeaderLabels({
        "Rank",
        "Song",
        "Rating",
        "Artist",
        "Popularity"
    });

    Song topSong;
    int rank = 0;

    while (rank < 10 && topHeap.removeMax(topSong))
    {
        chartsTable->insertRow(rank);

        chartsTable->setItem(
            rank, 0,
            new QTableWidgetItem(QString::number(rank + 1))
            );

        chartsTable->setItem(
            rank, 1,
            new QTableWidgetItem(
                QString::fromStdString(topSong.title)
                )
            );

        chartsTable->setItem(
            rank, 2,
            new QTableWidgetItem(
                QString::number(topSong.rating, 'f', 1)
                )
            );

        chartsTable->setItem(
            rank, 3,
            new QTableWidgetItem(QString::fromStdString(topSong.artist))
            );

        chartsTable->setItem(
            rank, 4,
            new QTableWidgetItem(QString::number(topSong.popularity))
            );

        rank++;
    }

    chartsTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    chartsTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #30264D;"
        "color: white;"
        "gridline-color: #7546E8;"
        "font-size: 14px;"
        "}"
        "QHeaderView::section {"
        "background-color: #7546E8;"
        "color: white;"
        "padding: 10px;"
        "font-weight: bold;"
        "}"
        );

    chartsLayout->addWidget(chartsTable);
    chartsLayout->addStretch();


    // MEDIAN RATING ANALYSIS

    QPushButton *medianButton = new QPushButton("Median Rating Analysis");
    medianButton->setStyleSheet(buttonStyle);
    chartsLayout->insertWidget(2, medianButton);

    connect(medianButton, &QPushButton::clicked, this, [this]() {
        vector<float> ratings;
        for (const Song &s : lib.getSongs()) ratings.push_back(s.rating);
        if (ratings.empty()) return;
        sort(ratings.begin(), ratings.end());
        float median = ratings[ratings.size() / 2];

        QStringList lines;
        for (const Song &s : lib.getSongs())
            if (s.rating >= median)
                lines << QString::fromStdString(s.title);

        QMessageBox box(this);
        box.setWindowTitle("Median Rating");
        box.setText(QString("Median rating: %1/10\n%2 songs are at or above it.")
                        .arg(median, 0, 'f', 1).arg(lines.size()));
        box.setDetailedText(lines.join("\n"));
        box.exec();
    });


    // ADD ALL PAGES

    QScrollArea *homeScroll = new QScrollArea();
    homeScroll->setWidgetResizable(true);
    homeScroll->setFrameShape(QFrame::NoFrame);
    homeScroll->setWidget(homePage);

    pages->addWidget(homeScroll);     // 0
    pages->addWidget(libraryPage);    // 1
    pages->addWidget(playlistPage);   // 2
    pages->addWidget(recommendPage);  // 3
    pages->addWidget(chartsPage);     // 4


    // SIDEBAR BUTTON CONNECTIONS

    connect(home, &QPushButton::clicked, pages, [pages]()
            {
                pages->setCurrentIndex(0);
            });

    connect(library, &QPushButton::clicked, pages, [pages]()
            {
                pages->setCurrentIndex(1);
            });

    connect(playlistButton, &QPushButton::clicked, pages, [pages]()
            {
                pages->setCurrentIndex(2);
            });

    connect(recommend, &QPushButton::clicked, pages, [pages]()
            {
                pages->setCurrentIndex(3);
            });

    connect(charts, &QPushButton::clicked, pages, [pages]()
            {
                pages->setCurrentIndex(4);
            });


    // MAIN LAYOUT

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(pages);
}


// DESTRUCTOR

MainWindow::~MainWindow()
{
    delete ui;
}
