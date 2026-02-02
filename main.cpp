//Meeting Room Conflict Finder

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <conio.h> 
#include <sstream>
#include <fstream>
#include <windows.h>

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13
#define KEY_ESC 27
#define KEY_SPACE 32

const int BLACK = 0;
const int BLUE = 1;
const int GREEN = 2;
const int CYAN = 3;
const int RED = 4;
const int MAGENTA = 5;
const int BROWN = 6;
const int LIGHTGRAY = 7;
const int DARKGRAY = 8;
const int LIGHTBLUE = 9;
const int LIGHTGREEN = 10;
const int LIGHTCYAN = 11;
const int LIGHTRED = 12;
const int LIGHTMAGENTA = 13;
const int YELLOW = 14;
const int WHITE = 15;


using namespace std;
HANDLE hConsoleOut; 

struct Meeting {
    int id;             
    string name;        
    int startTime;      
    int endTime;        
    string startStr;    
    string endStr;      
};

vector<Meeting> allMeetings;
int meetingIdCounter = 1;

void initConsole() {
    hConsoleOut = GetStdHandle(STD_OUTPUT_HANDLE);
}

void gotoxy(int x, int y) {
    COORD c;
    c.X = x; c.Y = y;
    SetConsoleCursorPosition(hConsoleOut, c);
}

void setColor(int color) {
    SetConsoleTextAttribute(hConsoleOut, color);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(hConsoleOut, &info);
}

void showCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 20;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(hConsoleOut, &info);
}

void drawBox(int left, int top, int width, int height) {
    int right = left + width;
    int bottom = top + height;

    gotoxy(left, top);       
    cout << char(201);   // ╔
    gotoxy(right, top);      
    cout << char(187);   // ╗
    gotoxy(left, bottom);    
    cout << char(200);   // ╚
    gotoxy(right, bottom);   
    cout << char(188);   // ╝

    for (int i = left + 1; i < right; i++) {
        gotoxy(i, top);    
        cout << char(205); // ═
        gotoxy(i, bottom); 
        cout << char(205);
    }
    for (int i = top + 1; i < bottom; i++) {
        gotoxy(left, i);  
        cout << char(186); // ║
        gotoxy(right, i); 
        cout << char(186);
    }
}

void centerBox(int width, int height, int &left, int &top) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);
    int screenWidth  = csbi.srWindow.Right + 1;
    int screenHeight = csbi.srWindow.Bottom + 1;
    left = (screenWidth - width) / 2;
    top  = (screenHeight - height) / 2;
    drawBox(left, top, width, height);
}

void loadingScreen(string text = "PROCESSING DATA") {
    system("cls");
    int l, t;
    centerBox(60, 6, l, t);

    setColor(LIGHTCYAN);
    gotoxy(l + 20, t + 2);
    cout << text;

    setColor(LIGHTGREEN);
    gotoxy(l + 5, t + 4);
    for (int i = 0; i < 50; i++) {
        cout << char(219);
        Sleep(15); 
    }
    setColor(LIGHTGRAY); 
}

void waitForBack(int l, int t) {
    hideCursor();
    setColor(LIGHTRED); 
    gotoxy(l + 2, t);
    cout << "[ < BACK ]";
    setColor(DARKGRAY); 
    cout << " (Press SPACE)";
    while(true) {
        int key = _getch();
        if (key == KEY_SPACE){ 
            return;
        }
    }
}

// HH:MM -> Minutes conversion
int timeToMinutes(string timeStr) {
    int h, m;
    char colon;
    stringstream ss(timeStr);
    ss >> h >> colon >> m;
    return h * 60 + m;
}

// Minutes -> HH:MM conversion
string minutesToTime(int minutes) {
    int h = minutes / 60;
    int m = minutes % 60;
    stringstream ss;
    ss << setfill('0') << setw(2) << h << ":" << setw(2) << m;
    return ss.str();
}

//Merge sort (O(N log N))
void merge(vector<Meeting>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<Meeting> L(n1), R(n2);

    for(int i=0; i<n1; i++){ 
        L[i] = arr[left + i];
    }
    for(int j=0; j<n2; j++){ 
        R[j] = arr[mid + 1 + j];
    }

    int i=0, j=0, k=left;
    while(i < n1 && j < n2) {
        if(L[i].startTime <= R[j].startTime){ 
            arr[k++] = L[i++];
        }
        else{ 
            arr[k++] = R[j++];
        }
    }
    while(i < n1){ 
        arr[k++] = L[i++];
    }
    while(j < n2){ 
        arr[k++] = R[j++];
    }
}

void mergeSort(vector<Meeting>& arr, int left, int right) {
    if(left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void saveToFile() {
    ofstream file("meetings.txt");
    if (!file) return;

    file << meetingIdCounter << "\n"; 
    for (const auto& m : allMeetings) {
        file << m.id << "|" << m.name << "|" << m.startStr << "|" << m.endStr << "\n";
    }
    file.close();
}

void loadFromFile() {
    ifstream file("meetings.txt");
    if (!file) return;

    file >> meetingIdCounter;
    file.ignore();

    string line;
    allMeetings.clear();

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string segment;
        vector<string> parts;

        while(getline(ss, segment, '|')) {
            parts.push_back(segment);
        }

        if(parts.size() == 4) {
            Meeting m;
            m.id = stoi(parts[0]);
            m.name = parts[1];
            m.startStr = parts[2];
            m.endStr = parts[3];
            m.startTime = timeToMinutes(m.startStr);
            m.endTime = timeToMinutes(m.endStr);
            allMeetings.push_back(m);
        }
    }
    file.close();
}

void calculateConflicts() {
    loadingScreen("ANALYZING CONFLICTS");
    system("cls");
    if (allMeetings.empty()) {
        int l, t; 
        centerBox(40, 5, l, t);
        gotoxy(l+2, t+2); 
        cout << "No meetings to analyze!";
        waitForBack(l, t+4);
        return;
    }
    
    mergeSort(allMeetings, 0, allMeetings.size() - 1);

    vector<Meeting> activeMeetings;
    int maxRooms = 0;
    vector<Meeting> peakMeetings;
    int peakTime = -1;

    for (const auto& curr : allMeetings) {
        // Remove ended meetings
        vector<Meeting> temp;
        for(const auto& act : activeMeetings) {
            if(act.endTime > curr.startTime) {
                temp.push_back(act);
            }
        }
        activeMeetings = temp;

        // Add current meeting
        activeMeetings.push_back(curr);

        // Check Max
        if(activeMeetings.size() > maxRooms) {
            maxRooms = activeMeetings.size();
            peakMeetings = activeMeetings;
            peakTime = curr.startTime;
        }
    }
    // Display Result
    system("cls");
    int l, t;
    centerBox(70, 15 + peakMeetings.size(), l, t);
    
    setColor(YELLOW);
    gotoxy(l+20, t+2); 
    cout << "CONFLICT ANALYSIS REPORT";
    setColor(LIGHTGRAY);
    
    gotoxy(l+5, t+4); 
    cout << "Minimum Rooms Required : " << maxRooms;
    gotoxy(l+5, t+5); 
    cout << "Peak Conflict Time     : " << minutesToTime(peakTime);
    
    setColor(LIGHTRED);
    gotoxy(l+5, t+7); 
    cout << "Meetings Causing Peak Conflict:";
    setColor(LIGHTGRAY);

    int y = t + 9;
    for(const auto& m : peakMeetings) {
        gotoxy(l+5, y++);
        cout << "ID: " << m.id << " | " << m.startStr << " - " << m.endStr << " | " << m.name;
    }

    waitForBack(l, y+1);
}

void drawMenu(int l, int t, int selected) {
    setColor(LIGHTCYAN);
    gotoxy(l + 18, t + 1); 
    cout << "MEETING ROOM SCHEDULER";
    setColor(LIGHTGRAY);

    string options[] = {
        "Add New Meeting",
        "View All Meetings",
        "Calculate Conflicts",
        "Clear All Data",
        "Exit System"
    };

    for (int i = 0; i < 5; i++) {
        gotoxy(l + 10, t + 4 + i);
        if (i == selected) {
            setColor(224); //Black text yellow background
            cout << " > " << options[i] << "               ";
        } 
        else {
            if (i==4){ 
                setColor(LIGHTRED); 
            }
            else{ 
                setColor(GREEN);
            }
            cout << "   " << options[i] << "               ";
        }
    }
    setColor(DARKGRAY);
    gotoxy(l + 12, t + 11); cout << "[UP/DOWN] Move, [ENTER] Select";
}

int main() {
    initConsole();
    loadFromFile();
    loadingScreen("LOADING SYSTEM");

    int selected = 0;
    while(true) {
        system("cls");
        int l, t;
        
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(hConsoleOut, &csbi);
        l = (csbi.srWindow.Right - 60) / 2;
        t = (csbi.srWindow.Bottom - 14) / 2;

        hideCursor();
        drawBox(l, t, 60, 14);
        drawMenu(l, t, selected);

        int key = _getch();
        if (key == 224) { // Arrow Keys
            key = _getch();
            if (key == KEY_UP) {
                selected--;
                if(selected < 0) selected = 4;
            } 
            else if (key == KEY_DOWN) {
                selected++;
                if(selected > 4){ 
                    selected = 0;
                }
            }
        } else if (key == KEY_ENTER) {
            showCursor();
            
            if (selected == 0) { // Add
                loadingScreen("LOADING...");
                system("cls");
                int bl, bt; centerBox(60, 10, bl, bt);
                
                Meeting m;
                m.id = meetingIdCounter;

                gotoxy(bl+2, bt+2); 
                cout << "Meeting Name: ";
                while(kbhit()) getch(); // Clear buffer
                getline(cin, m.name);

                gotoxy(bl+2, bt+4); 
                cout << "Start Time (HH:MM): ";
                cin >> m.startStr;
                
                gotoxy(bl+2, bt+6); 
                cout << "End Time   (HH:MM): ";
                cin >> m.endStr;
                cin.ignore();

                m.startTime = timeToMinutes(m.startStr);
                m.endTime = timeToMinutes(m.endStr);

                if (m.startTime >= m.endTime) {
                    setColor(LIGHTRED);
                    gotoxy(bl+2, bt+8); 
                    cout << "Error: Invalid time range!";
                } 
                else {
                    allMeetings.push_back(m);
                    meetingIdCounter++;
                    saveToFile();
                    setColor(LIGHTGREEN);
                    gotoxy(bl+2, bt+8); 
                    cout << "Meeting Added Successfully!";
                }
                waitForBack(bl, bt+9);
            }
            else if (selected == 1) { // View
                loadingScreen("LOADING DATA");
                system("cls");
                int bl, bt; 
                int height = max(8, (int)allMeetings.size() + 6);
                centerBox(70, height, bl, bt);

                if(allMeetings.empty()) {
                    gotoxy(bl+2, bt+2); 
                    cout << "No meetings found.";
                } 
                else {
                    mergeSort(allMeetings, 0, allMeetings.size()-1);
                    
                    setColor(LIGHTCYAN);
                    gotoxy(bl+2, bt+1); 
                    cout << setw(5) << "ID" << setw(20) << "NAME" << setw(15) << "TIME";
                    setColor(LIGHTGRAY);
                    
                    int y = bt+3;
                    for(const auto& m : allMeetings) {
                        gotoxy(bl+2, y++);
                        cout << setw(5) << m.id << setw(20) << m.name.substr(0,18) << setw(15) << (m.startStr + "-" + m.endStr);
                    }
                }
                waitForBack(bl, bt + height - 1);
            }
            else if (selected == 2) {
                calculateConflicts();
            }
            else if (selected == 3) {
                loadingScreen("PROCESSING");
                system("cls");
                allMeetings.clear();
                meetingIdCounter = 1;
                saveToFile();
                int bl, bt; 
                centerBox(40, 5, bl, bt);
                setColor(LIGHTGREEN);
                gotoxy(bl+5, bt+2); 
                cout << "All Data Cleared!";
                waitForBack(bl, bt+4);
            }
            else if (selected == 4) { // Exit
                loadingScreen("SAVING & EXITING");
                system("cls");
                break;
            }
        }
    }
    return 0;
}