#include "raylib.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <vector>
#include <ctime>
#include <algorithm>
#include <cmath>
#include <map>
#include <unordered_map>
#include <unordered_set>

using namespace std;

Color powderBlue = (Color){176, 224, 230, 255};
Color softPink = (Color){253, 209, 211, 255};
Color darkTurquoise = (Color){0, 206, 209, 255};
Color mutedMauve = (Color){195, 155, 170, 255};
Color slateBlue = (Color){110, 122, 148, 255};
Color coolGrayBlue = (Color){163, 179, 198, 255};
Color navyBlue = (Color){0, 0, 128, 255};
Color mintGreen = (Color){170, 240, 209, 255};
Color skyBlue = (Color){135, 206, 235, 255};
Color deepPlum = (Color){75, 0, 130, 255};
Color forestGreen = (Color){1, 68, 33, 255};
Color burgundy = (Color){128, 0, 32, 255};
Color darkTeal = (Color){0, 77, 77, 255};
Color chocolate = (Color){56, 24, 25, 255};
Color babyBlue = (Color){191, 239, 255, 255};
Color midnightBlue = (Color){25, 25, 112, 255};
Color lightLilac = (Color){216, 183, 221, 255};
 
class User
{
public:
    string currentUsername;

    bool register_user(const string &username, const string &password)
    {
        ifstream readFile("users.txt");
        string existingUser, existingPass;

        while (readFile >> existingUser >> existingPass)
        {
            if (existingUser == username)
            {
                readFile.close();
                return false;
            }
        }
        readFile.close();

        ofstream writeFile("users.txt", ios::app);
        writeFile << username << " " << password << endl;
        writeFile.close();

        currentUsername = username;
        return true;
    }

    bool login(const string &username, const string &password)
    {
        ifstream readFile("users.txt");
        string existingUser, existingPass;

        while (readFile >> existingUser >> existingPass)
        {
            if (existingUser == username && existingPass == password)
            {
                currentUsername = username;
                readFile.close();
                return true;
            }
        }
        readFile.close();
        return false;
    }
};

bool isleapyear(int y)
{
    return ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0);
}

int daysinmonth(int m, int y)
{
    switch (m)
    {
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        return 31;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case 2:
        return isleapyear(y) ? 29 : 28;
    default:
        return 30;
    }
}

class Date
{
private:
    int day, month, year;

public:
    Date(int d = 1, int m = 1, int y = 2000) : day(d), month(m), year(y) {}
    Date get_today()
    {
        time_t now = time(0);
        tm *ltm = localtime(&now);
        return Date(ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
    }
    int toDays() const
    {
        int days = day;
        for (int y = 0; y < year; ++y)
            days += isleapyear(y) ? 366 : 365;
        for (int m = 1; m < month; ++m)
            days += daysinmonth(m, year);
        return days;
    }
    int daysBetween(const Date &d2) const
    {
        return abs(this->toDays() - d2.toDays());
    }
    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
};

vector<Date> readDatesFromFile(const string &filename)
{
    vector<Date> dates;
    ifstream file(filename);
    int y, m, d;
    while (file >> y >> m >> d)
    {
        dates.push_back(Date(d, m, y));
    }
    return dates;
}

void askForInitialDates(const string &filename, vector<Date> &dates, int count = 4)
{
    ofstream file(filename);
    for (int i = 0; i < count; ++i)
    {
        if (i< dates.size())
        {
            file << dates[i].getYear() << " " << dates[i].getMonth() << " " << dates[i].getDay() << endl;
        }
    }
    file.close();
}

int calculateAverageCycleLength(const vector<Date> &dates)
{
    if (dates.size() < 2)
        return 28;
    int total = 0;
    for (size_t i = 1; i < dates.size(); ++i)
    {
        total += dates[i].daysBetween(dates[i - 1]);
    }
    return total / (dates.size() - 1);
}

double calculateCycleStandardDeviation(const vector<Date> &dates)
{
    if (dates.size() < 2)
        return 0.0;
    vector<int> cycles;
    for (size_t i = 1; i < dates.size(); ++i)
    {
        cycles.push_back(dates[i].daysBetween(dates[i - 1]));
    }
    double sum = 0;
    for (int c : cycles)
        sum += c;
    double mean = sum / cycles.size();
    double variance = 0;
    for (int c : cycles)
        variance += (c - mean) * (c - mean);
    variance /= cycles.size();
    return sqrt(variance);
}

class Date_predict
{
private:
    int cycle_length;
    int day, month, year;
    int newday, newmonth, newyear;

public:
    void set_data(int d, int m, int y, int cl)
    {
        day = d;
        month = m;
        year = y;
        cycle_length = cl;
    }

    void predict_next_period()
    {
        newmonth = month;
        newyear = year;
        newday = day + cycle_length;
        while (newday > daysinmonth(newmonth, newyear))
        {
            newday -= daysinmonth(newmonth, newyear);
            newmonth++;
            if (newmonth > 12)
            {
                newmonth = 1;
                newyear++;
            }
        }
    }
    int get_new_day() { return newday; }
    int get_new_month() { return newmonth; }
    int get_new_year() { return newyear; }
};

string getPhaseName(int dslp, int cycleLength)
{
    int lutealLength = 14;
    int ovulationDay = cycleLength - lutealLength;

    if (dslp <= 5)
        return "Bleeding Phase";
    else if (dslp <= ovulationDay - 2)
        return "Follicular Phase";
    else if (dslp <= ovulationDay + 1)
        return "Ovulation Phase";
    else if (dslp <= cycleLength)
        return "Luteal Phase";
    else
        return "Cycle May Have Restarted or Is Late";
}

class DietSuggestor
{
private:
    int screenWidth, screenHeight;
    map<string, vector<string>> dietMap;
    bool showDietPage = false;
    Rectangle dietButton = {50, 470, 200, 40};
    Rectangle backButton = {400, 500, 200, 50};

public:
    void ShowDietPage() { showDietPage = true; }
    void HideDietPage() { showDietPage = false; }
    bool IsDietPageVisible() const { return showDietPage; }

    DietSuggestor(int width, int height) : screenWidth(width), screenHeight(height)
    {
        // Initialize button positions
        dietButton = {50, 470, 200, 40};
        backButton = {400, 500, 200, 50};
        dietMap["Bleeding Phase"] = {
            " Iron-rich foods (spinach, red meat)",
            " Warm soups and herbal teas",
            " Dark chocolate for magnesium",
            " Hydrate with warm water"};

        dietMap["Follicular Phase"] = {
            " Fresh vegetables (kale, broccoli)",
            " Fruits (berries, apples)",
            " Lean proteins (chicken, fish)",
            " Whole grains and seeds"};

        dietMap["Ovulation Phase"] = {
            " Zinc-rich foods (nuts, seeds)",
            " Antioxidants (berries, dark greens)",
            " Omega-3s (salmon, flaxseeds)",
            " Light, cooling foods"};

        dietMap["Luteal Phase"] = {
            " Magnesium-rich foods (bananas, nuts)",
            " Complex carbs (sweet potatoes)",
            " Calcium-rich foods (yogurt, cheese)",
            " Small frequent meals"};
    }

    void Update(const string &currentPhase)
    {
        if (showDietPage)
        {
            if (CheckCollisionPointRec(GetMousePosition(), backButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                showDietPage = false;
            }
        }
        else
        {
            if (CheckCollisionPointRec(GetMousePosition(), dietButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                showDietPage = true;
            }
        }
    }

    void DrawMainButton()
    {
        DrawRectangleRec(dietButton, DARKPURPLE);
        DrawText("Diet Suggestions", dietButton.x + 20, dietButton.y + 10, 20, WHITE);
    }

    void DrawDietPage(const string &currentPhase)
    {
        if (!showDietPage)
            return;

        // Draw full-screen overlay
        DrawRectangle(0, 0, screenWidth, screenHeight, softPink);
        // Draw title
        DrawText("DIET RECOMMENDATIONS", screenWidth / 2 - MeasureText("DIET RECOMMENDATIONS", 30) / 2, 50, 30, burgundy);
        // Draw phase info
        DrawText(TextFormat("For: %s", currentPhase.c_str()), screenWidth / 2 - MeasureText(currentPhase.c_str(), 25) / 2, 100, 25, deepPlum);
        // Draw recommendations
        if (dietMap.find(currentPhase) != dietMap.end())
        {
            int yPos = 180;
            for (const auto &item : dietMap[currentPhase])
            {
                DrawText(item.c_str(), screenWidth / 2 - MeasureText(item.c_str(), 22) / 2, yPos, 22, deepPlum);
                yPos += 40;
            }
        }
        else
        {
            DrawText("No specific diet recommendations available",
                     screenWidth / 2 - MeasureText("No specific diet recommendations available", 22) / 2,
                     180, 22, deepPlum);
        }

        // Draw back button
        backButton = {400, 500, 220, 50};
        DrawRectangleRec(backButton, chocolate);
        DrawText("Back to Dashboard",
                 backButton.x + backButton.width / 2 - MeasureText("Back to Dashboard", 20) / 2, backButton.y + 15, 20, WHITE);
    }
};

class SymptomTracker
{

private:
    int screenWidth, screenHeight;
    map<string, vector<string>> reliefMap;
    vector<pair<string, string>> keywordToSymptom;
    bool showSymptomPage = false;
    bool showRelief = false;
    string selectedSymptom;
    Rectangle backButton = {400, 500, 200, 50};

public:
    string userInput = "";
    bool submitted = false;
    vector<string> matchedReliefs;
    SymptomTracker(int width, int height);
    Rectangle symptomButton;

    static string toLower(const string &str)
    {
        string s = str;
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        return s;
    }

    vector<string> getMatchedReliefs(const string &input)
    {
        vector<string> tips;
        string loweredInput = toLower(input);

        unordered_set<string> matchedSymptoms; // to avoid duplicates

        for (const auto &pair : keywordToSymptom)
        {
            const string &keyword = pair.first;
            const string &canonical = pair.second;

            if (loweredInput.find(keyword) != string::npos)
            {
                if (matchedSymptoms.find(canonical) == matchedSymptoms.end())
                {
                    matchedSymptoms.insert(canonical);
                    auto it = reliefMap.find(canonical);
                    if (it != reliefMap.end())
                    {
                        tips.insert(tips.end(), it->second.begin(), it->second.end());
                    }
                }
            }
        }
        return tips;
    }

    void DrawMainButton()
    {
        DrawRectangleRec(symptomButton, midnightBlue);
        DrawText("Symptom Relief", symptomButton.x + 20, symptomButton.y + 10, 20, WHITE);
    }

    void DrawSymptomPage()
    {
        if (!showSymptomPage)
            return;

        // Draw full-screen overlay
        DrawRectangle(0, 0, screenWidth, screenHeight, RAYWHITE);

        // Draw back button
        DrawRectangleRec(backButton, DARKBLUE);
        DrawText("Back to Dashboard",
                 backButton.x + backButton.width / 2 - MeasureText("Back to Dashboard", 20) / 2, backButton.y + 15, 20, WHITE);
    }

    const vector<string> &GetReliefTips() const
    {
        static const vector<string> empty;
        auto it = reliefMap.find(selectedSymptom);
        return it != reliefMap.end() ? it->second : empty;
    }
};

SymptomTracker::SymptomTracker(int width, int height)
    : screenWidth(width),
      screenHeight(height),
      symptomButton{50, 520, 200, 40}

{
    // Initialize reliefMap
    reliefMap["Cramps"] = {
        "Apply heating pad to abdomen",
        "Gentle yoga stretches",
        "Drink warm herbal tea",
        "Over-the-counter pain relief"};

    reliefMap["Bloating"] = {
        "Peppermint or ginger tea",
        "Avoid salty foods",
        "Gentle abdominal massage",
        "Stay hydrated"};

    reliefMap["Headache"] = {
        "Cold compress on forehead",
        "Hydrate with electrolytes",
        "Rest in a dark room",
        "Caffeine in moderation"};

    reliefMap["Fatigue"] = {
        "Short naps (20-30 min)",
        "Iron-rich foods",
        "Gentle walking for energy",
        "Stay hydrated"};

    reliefMap["Mood Swings"] = {
        "Journal your feelings",
        "Deep breathing exercises",
        "Call a supportive friend",
        "Gentle exercise",
        "Eat foods rich in omega-3 (e.g., nuts, fish)",
        "Limit caffeine and sugar"};

    reliefMap["Back Pain"] = {
        "Warm bath or heating pad",
        "Gentle back stretches",
        "Massage lower back area",
        "Maintain good posture"};

    reliefMap["Nausea"] = {
        "Sip ginger or peppermint tea",
        "Eat small, bland meals",
        "Lie down with head elevated",
        "Try deep breathing exercises"};

    reliefMap["Breast Tenderness"] = {
        "Wear a supportive bra",
        "Reduce caffeine and salt intake",
        "Apply warm compress",
        "Take Vitamin E-rich foods (e.g., sunflower seeds)"};

    reliefMap["Acne"] = {
        "Cleanse skin gently twice a day",
        "Avoid heavy makeup or oily products",
        "Stay hydrated and eat veggies",
        "Apply aloe vera or tea tree oil"};

    reliefMap["Diarrhea"] = {
        "Eat bland foods (banana, rice, toast)",
        "Drink electrolyte-rich fluids",
        "Avoid dairy and fatty foods",
        "Take probiotics (yogurt, supplements)"};

    reliefMap["Constipation"] = {
        "Increase fiber intake (fruits, whole grains)",
        "Stay hydrated",
        "Gentle belly massage",
        "Take a short walk"};

    reliefMap["Dizziness"] = {
        "Sit or lie down immediately",
        "Slowly sip water or electrolyte drink",
        "Avoid sudden movements",
        "Eat iron-rich foods"};

    reliefMap["Insomnia"] = {
        "Maintain a consistent sleep schedule",
        "Avoid screens before bedtime",
        "Try chamomile or lavender tea",
        "Practice meditation or deep breathing"};

    reliefMap["Anxiety"] = {
        "Practice mindfulness meditation",
        "Talk to a trusted friend",
        "Limit caffeine and sugar",
        "Engage in light physical activity",
        "Listen to calming music"};

    reliefMap["Depression"] = {
        "Reach out to a supportive person",
        "Journal your thoughts",
        "Get sunlight exposure",
        "Light exercise (like walking)",
        "Avoid alcohol and junk food"};

    reliefMap["Hot Flashes"] = {
        "Wear loose, breathable clothing",
        "Avoid spicy foods and caffeine",
        "Stay in a cool environment",
        "Practice slow deep breathing"};

    reliefMap["Joint Pain"] = {
        "Apply warm compress",
        "Do low-impact exercises (e.g., swimming, stretching)",
        "Stay hydrated",
        "Take anti-inflammatory foods (like turmeric, ginger)"};

    reliefMap["Appetite Changes"] = {
        "Eat balanced meals regularly",
        "Keep healthy snacks nearby",
        "Avoid processed sugar",
        "Drink water before meals"};

    keywordToSymptom = {
        {"cramp", "Cramps"},
        {"bloat", "Bloating"},
        {"head", "Headache"},
        {"fatigue", "Fatigue"},
        {"tired", "Fatigue"},
        {"exhaust", "Fatigue"},
        {"mood", "Mood Swings"},
        {"breast", "Breast Tenderness"},
        {"emotion", "Mood Swings"},
        {"sad", "Mood Swings"},
        {"irritat", "Mood Swings"},
        {"back", "Back Pain"},
        {"abdomen", "Back Pain"},
        {"nausea", "Nausea"},
        {"vomit", "Nausea"},
        {"acne", "Acne"},
        {"pimple", "Acne"},
        {"diarrhea", "Diarrhea"},
        {"dizz", "Dizziness"},
        {"constipation", "Constipation"},
        {"sleep", "Insomnia"},
        {"insomnia", "Insomnia"},
        {"anxiety", "Anxiety"},
        {"anxious", "Anxiety"},
        {"nervous", "Anxiety"},
        {"panic", "Anxiety"},
        {"depress", "Depression"},
        {"hopeless", "Depression"},
        {"hot", "Hot Flashes"},
        {"sweat", "Hot Flashes"},
        {"joint", "Joint Pain"},
        {"knee", "Joint Pain"},
        {"elbow", "Joint Pain"},
        {"appetite", "Appetite Changes"},
        {"hungry", "Appetite Changes"},
        {"overeat", "Appetite Changes"}};
}
// GUI STATES
enum AppState
{
    LOGIN,
    INITIAL_DATES,
    MAIN_DASHBOARD,
    ADD_NEW_DATE,
    PHASE_RESULT,
    SYMPTOM_SELECTION,
    SYMPTOM_RELIEF
};

int main()
{

    const int screenWidth = 1000;
    const int screenHeight = 700;
    InitWindow(screenWidth, screenHeight, "Period Tracker");
    SetTargetFPS(60);

    // GUI variables
    char username[256] = "";
    char password[256] = "";
    char dateInput[12][256] = {""};
    int currentInputField = 0;
    bool showPassword = false;
    bool isRegistering = false;
    string message = "";

    User user;
    AppState currentState = LOGIN;
    vector<Date> periodDates;
    string userDataFile;
    int cycleLength = 28;
    double cycleStdDev = 0;
    Date lastPeriodDate;
    Date today;
    Rectangle dateBoxes[12]; // 4 dates * 3 fields

    int dslp = 0;
    string currentPhase = "";
    bool showPhase = false;

    DietSuggestor dietSuggestor(screenWidth, screenHeight);
    SymptomTracker symptomTracker(screenWidth, screenHeight);
    
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(softPink);

        switch (currentState)
        {
        case LOGIN:
        {
        
            DrawText("Period Tracker", screenWidth / 2 - MeasureText("Period Tracker", 40) / 2, 50, 40, burgundy);

            // Username field
            DrawText("Username:", 190, 150, 20, DARKGRAY);
            Rectangle usernameBox = {300, 150, 300, 30};
            DrawRectangleRec(usernameBox, coolGrayBlue);
            DrawText(username, usernameBox.x + 5, usernameBox.y + 5, 20, BLACK);

            // Password field
            DrawText("Password:", 190, 200, 20, DARKGRAY);
            Rectangle passwordBox = {300, 200, 300, 30};
            DrawRectangleRec(passwordBox, coolGrayBlue);
            if (showPassword)
            {
                DrawText(password, passwordBox.x + 5, passwordBox.y + 5, 20, BLACK);
            }
            else
            {
                string hiddenPass(strlen(password), '*');
                DrawText(hiddenPass.c_str(), passwordBox.x + 5, passwordBox.y + 5, 20, BLACK);
            }

            // Show password toggle
            Rectangle showPassBtn = {610, 200, 30, 30};
            DrawRectangleRec(showPassBtn, showPassword ? GREEN : RED);
            DrawText("👁", showPassBtn.x + 5, showPassBtn.y + 5, 20, WHITE);

            // Login/Register buttons
            Rectangle loginBtn = {300, 250, 150, 40};
            Rectangle registerBtn = {450, 250, 150, 40};

            DrawRectangleRec(loginBtn, isRegistering ? WHITE : mutedMauve);
            DrawRectangleRec(registerBtn, isRegistering ? mutedMauve : WHITE);

            DrawText("Login", loginBtn.x + 45, loginBtn.y + 10, 20, isRegistering ? DARKGRAY : WHITE);
            DrawText("Register", registerBtn.x + 30, registerBtn.y + 10, 20, isRegistering ? WHITE : DARKGRAY);

            // Submit button
            Rectangle submitBtn = {300, 300, 300, 40};
            DrawRectangleRec(submitBtn, midnightBlue);
            DrawText(isRegistering ? "Register" : "Login", submitBtn.x + 120, submitBtn.y + 10, 20, WHITE);

            // Message display
            DrawText(message.c_str(), 300, 350, 20, RED);

            // Handle input
            if (CheckCollisionPointRec(GetMousePosition(), usernameBox))
            {
                currentInputField = 0;
            }
            else if (CheckCollisionPointRec(GetMousePosition(), passwordBox))
            {
                currentInputField = 1;
            }

            if (CheckCollisionPointRec(GetMousePosition(), showPassBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                showPassword = !showPassword;
            }

            if (CheckCollisionPointRec(GetMousePosition(), loginBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                isRegistering = false;
                message = "";
            }

            if (CheckCollisionPointRec(GetMousePosition(), registerBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                isRegistering = true;
                message = "";
            }

            // Handle text input
            int key = GetCharPressed();
            while (key > 0)
            {
                if (currentInputField == 0 && strlen(username) < 255)
                {
                    username[strlen(username)] = (char)key;
                    username[strlen(username) + 1] = '\0';
                }
                else if (currentInputField == 1 && strlen(password) < 255)
                {
                    password[strlen(password)] = (char)key;
                    password[strlen(password) + 1] = '\0';
                }
                else if (currentInputField >= 2 && currentInputField < 14) // 12 fields
                {
                    int len = strlen(dateInput[currentInputField - 2]);
                    int maxLen = ((currentInputField - 2) % 3 == 0) ? 4 : 2; // YYYY: 4 digits, MM/DD: 2 digits

                    if (key >= '0' && key <= '9' && len < maxLen)
                    {
                        dateInput[currentInputField - 2][len] = (char)key;
                        dateInput[currentInputField - 2][len + 1] = '\0';
                    }
                }

                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE))
            {
                if (currentInputField == 0 && strlen(username) > 0)
                {
                    username[strlen(username) - 1] = '\0';
                }
                else if (currentInputField == 1 && strlen(password) > 0)
                {
                    password[strlen(password) - 1] = '\0';
                }
                else if (currentInputField >= 2 && currentInputField < 14)
                {
                    int len = strlen(dateInput[currentInputField - 2]);
                    if (len > 0)
                    {
                        dateInput[currentInputField - 2][len - 1] = '\0';
                    }
                }
            }

            // Handle submit
            if (CheckCollisionPointRec(GetMousePosition(), submitBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                if (strlen(username) == 0 || strlen(password) == 0)
                {
                    message = "Please enter both username and password";
                }
                else
                {
                    bool success = isRegistering ? user.register_user(username, password) : user.login(username, password);

                    if (success)
                    {
                        userDataFile = user.currentUsername + "_dates.txt";
                        periodDates = readDatesFromFile(userDataFile);
                        // Clear the input fields
                        username[0] = '\0';
                        password[0] = '\0';

                        if (periodDates.size() >= 4)
                        {
                            cycleLength = calculateAverageCycleLength(periodDates);
                            cycleStdDev = calculateCycleStandardDeviation(periodDates);
                            lastPeriodDate = periodDates.back();
                            today = Date().get_today();
                            currentState = MAIN_DASHBOARD;
                        }
                        else
                        {
                            currentInputField = 2;
                            for (int i = 0; i < 12; i++)
                                dateInput[i][0] = '\0';
                            currentState = INITIAL_DATES;
                        }
                    }
                    else
                    {
                        message = isRegistering ? "Registration failed (username exists)" : "Login failed";
                    }
                }
            }
            break;
        }

        case INITIAL_DATES:
        {
            // Initial dates entry screen
            DrawText("Welcome!", 100, 30, 30, burgundy);
            DrawText("Please enter your last 4 period dates:", 100, 70, 30, burgundy);

            int boxIndex = 0;
            for (int i = 0; i < 4; i++)
            {
                DrawText(TextFormat("Period #%d (YYYY MM DD):", i + 1), 100, 120 + i * 80, 20, deepPlum);

                for (int j = 0; j < 3; j++)
                {
                    Rectangle box = {400 + j * 100, 120 + i * 80, 80, 30};
                    dateBoxes[boxIndex] = box; // store the box
                    DrawRectangleRec(box, (currentInputField == boxIndex + 2) ? mintGreen : mutedMauve);
                    DrawRectangleLinesEx(box, 2, DARKGRAY);
                    DrawText(dateInput[boxIndex], box.x + 5, box.y + 5, 20, BLACK);
                    boxIndex++;
                }
            }
            for (int i = 0; i < 12; i++)
            {
                if (CheckCollisionPointRec(GetMousePosition(), dateBoxes[i]) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    currentInputField = i + 2; // offset: username=0, password=1, date fields=2-13
                }
            }

            Rectangle submitBtn = {300, 450, 200, 40};
            DrawRectangleRec(submitBtn, forestGreen);
            DrawText("Submit Dates", submitBtn.x + 40, submitBtn.y + 10, 20, WHITE);

            // Handle input
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                for (int i = 0; i < 4; i++)
                {
                    for (int j = 0; j < 3; j++)
                    {
                        Rectangle box = {400 + j * 100, 120 + i * 80, 80, 30};
                        if (CheckCollisionPointRec(GetMousePosition(), box))
                        {
                            currentInputField = i * 3 + j + 2; // add +2 offset here
                        }
                    }
                }
            }

            int key = GetCharPressed();
            while (key > 0)
            {
                if (key >= '0' && key <= '9' && currentInputField >= 2 && currentInputField < 14)
                {
                    int index = currentInputField - 2;
                    int len = strlen(dateInput[index]);
                    int maxLen = (index % 3 == 0) ? 4 : 2; // YYYY = 4, MM/DD = 2
                    if (len < maxLen)
                    {
                        dateInput[index][len] = (char)key;
                        dateInput[index][len + 1] = '\0';
                    }
                }
                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE))
            {
                if (currentInputField >= 2 && currentInputField < 14)
                {
                    int len = strlen(dateInput[currentInputField - 2]);
                    if (len > 0)
                    {
                        dateInput[currentInputField - 2][len - 1] = '\0';
                    }
                }
            }

            // Handle submit
            if (CheckCollisionPointRec(GetMousePosition(), submitBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                bool allValid = true;
                vector<Date> tempDates;

                for (int i = 0; i < 4; i++)
                {
                    int y = atoi(dateInput[i * 3]);
                    int m = atoi(dateInput[i * 3 + 1]);
                    int d = atoi(dateInput[i * 3 + 2]);

                    if (y >= 2000 && y <= 2100 && m >= 1 && m <= 12 && d >= 1 && d <= daysinmonth(m, y))
                    {
                        tempDates.push_back(Date(d, m, y));
                    }
                    else
                    {
                        allValid = false;
                        break;
                    }
                }

                if (allValid && tempDates.size() == 4)
                {
                    ofstream file(userDataFile);
                    for (Date &d : tempDates)
                    {
                        file << d.getYear() << " " << d.getMonth() << " " << d.getDay() << endl;
                    }
                    file.close();

                    periodDates = tempDates;
                    cycleLength = calculateAverageCycleLength(periodDates);
                    cycleStdDev = calculateCycleStandardDeviation(periodDates);
                    lastPeriodDate = periodDates.back();
                    today = Date().get_today();
                    currentState = MAIN_DASHBOARD;
                }
                else
                {
                    message = "Please enter all 4 valid dates!";
                }
            }
            break;
        }

        case MAIN_DASHBOARD:
        {
            // Main dashboard with predictions
            DrawText("Period Tracker Dashboard", 50, 30, 30, burgundy);
            // Display user info
            DrawText(TextFormat("USER: %s", user.currentUsername.c_str()), 50, 80, 20, darkTeal);
            // Display last period date
            DrawText(TextFormat("Last period: %d/%d/%d",
                                lastPeriodDate.getYear(), lastPeriodDate.getMonth(), lastPeriodDate.getDay()),
                     50, 120, 20, deepPlum);

            // Display cycle info
            DrawText(TextFormat("Average cycle length: %d days", cycleLength), 50, 160, 20, deepPlum);
            DrawText(TextFormat("Cycle variation: ±%.0f days", cycleStdDev), 50, 190, 20, deepPlum);

            // Calculate and display next period prediction
            Date_predict dpMin, dpMax;
            dpMin.set_data(lastPeriodDate.getDay(), lastPeriodDate.getMonth(),
                           lastPeriodDate.getYear(), cycleLength - (int)round(cycleStdDev));
            dpMin.predict_next_period();

            dpMax.set_data(lastPeriodDate.getDay(), lastPeriodDate.getMonth(),
                           lastPeriodDate.getYear(), cycleLength + (int)round(cycleStdDev));
            dpMax.predict_next_period();

            DrawText("Next period expected between:", 50, 240, 20, midnightBlue);
            DrawText(TextFormat("%d/%d/%d and %d/%d/%d",
                                dpMin.get_new_year(), dpMin.get_new_month(), dpMin.get_new_day(),
                                dpMax.get_new_year(), dpMax.get_new_month(), dpMax.get_new_day()),
                     50, 270, 20, midnightBlue);

            // Days since last period
            int daysSince = today.daysBetween(lastPeriodDate);
            DrawText(TextFormat("Days since last period: %d", daysSince), 50, 320, 20,
                     daysSince > cycleLength + (int)round(cycleStdDev) ? RED : deepPlum);

            // Add new period date button
            Rectangle newPeriodBtn = {50, 370, 200, 40};
            DrawRectangleRec(newPeriodBtn, darkTurquoise);
            DrawText("Add New Period", newPeriodBtn.x + 20, newPeriodBtn.y + 10, 20, WHITE);

            if (CheckCollisionPointRec(GetMousePosition(), newPeriodBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {

                currentInputField = 2; // reuse input fields
                for (int i = 0; i < 3; i++)
                    dateInput[i][0] = '\0';
                message = "";
                currentState = ADD_NEW_DATE;
            }

            // add phase predict button
            Rectangle predictPhaseBtn = {50, 420, 200, 40};
            DrawRectangleRec(predictPhaseBtn, darkTeal);
            DrawText("Predict Phase", predictPhaseBtn.x + 20, predictPhaseBtn.y + 10, 20, WHITE);

            if (CheckCollisionPointRec(GetMousePosition(), predictPhaseBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                dslp = today.daysBetween(lastPeriodDate); // days since last period
                currentPhase = getPhaseName(dslp, cycleLength);
                currentState = PHASE_RESULT;
            }
            if (showPhase)
            {
                DrawText(("Current Phase: " + currentPhase).c_str(), 50, 480, 20, DARKGRAY);
            }

            dietSuggestor.DrawMainButton();
            dietSuggestor.Update(currentPhase);
            if (currentState == MAIN_DASHBOARD)
            {
                dietSuggestor.DrawDietPage(currentPhase);
            }
            symptomTracker.DrawMainButton();

            if (CheckCollisionPointRec(GetMousePosition(), symptomTracker.symptomButton) &&
                IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                currentState = SYMPTOM_SELECTION;
            }
            symptomTracker.DrawSymptomPage();

            break;
        }
        
        case ADD_NEW_DATE:
        {
            DrawText("Add a New Period Date (YYYY MM DD):", 100, 50, 30, burgundy);
            // Draw input boxes
            for (int i = 0; i < 3; i++)
            {
                dateBoxes[i] = {400.0f + i * 100.0f, 100.0f, 80.0f, 40.0f};
                DrawRectangleRec(dateBoxes[i], (currentInputField == i + 2) ? mintGreen : mutedMauve);
                DrawRectangleLinesEx(dateBoxes[i], 2, DARKGRAY);
                DrawText(dateInput[i], dateBoxes[i].x + 5, dateBoxes[i].y + 10, 20, BLACK);
            }
            // Handle input focus
            for (int i = 0; i < 3; i++)
            {
                if (CheckCollisionPointRec(GetMousePosition(), dateBoxes[i]) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    currentInputField = i + 2;
                }
            }
            // Input keys
            int key = GetCharPressed();
            while (key > 0)
            {
                if (key >= '0' && key <= '9' && currentInputField >= 2 && currentInputField < 5)
                {
                    int idx = currentInputField - 2;
                    int len = strlen(dateInput[idx]);
                    int maxLen = (idx == 0) ? 4 : 2; // YYYY = 4, MM/DD = 2
                    if (len < maxLen)
                    {
                        dateInput[idx][len] = (char)key;
                        dateInput[idx][len + 1] = '\0';
                    }
                }
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE))
            {
                if (currentInputField >= 2 && currentInputField < 5)
                {
                    int idx = currentInputField - 2;
                    int len = strlen(dateInput[idx]);
                    if (len > 0)
                    {
                        dateInput[idx][len - 1] = '\0';
                    }
                }
            }
            // Submit and Cancel buttons
            Rectangle submitBtn = {400, 200, 120, 40};
            Rectangle cancelBtn = {540, 200, 120, 40};

            DrawRectangleRec(submitBtn, forestGreen);
            DrawText("Submit", submitBtn.x + 20, submitBtn.y + 10, 20, WHITE);

            DrawRectangleRec(cancelBtn, MAROON);
            DrawText("Cancel", cancelBtn.x + 20, cancelBtn.y + 10, 20, WHITE);
            // Handle cancel
            if (CheckCollisionPointRec(GetMousePosition(), cancelBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                currentState = MAIN_DASHBOARD;
            }
            // Handle submit
            if (CheckCollisionPointRec(GetMousePosition(), submitBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                int y = atoi(dateInput[0]);
                int m = atoi(dateInput[1]);
                int d = atoi(dateInput[2]);

                if (y >= 2000 && y <= 2100 && m >= 1 && m <= 12 && d >= 1 && d <= daysinmonth(m, y))
                {
                    Date newDate(d, m, y);
                    Date lpd = periodDates.back();

                    if (newDate.getDay() == lpd.getDay() &&
                        newDate.getMonth() == lpd.getMonth() &&
                        newDate.getYear() == lpd.getYear())
                    {
                        message = "Date already recorded. Skipping.";
                    }
                    else
                    {
                        ofstream file(userDataFile, ios::app);
                        file << y << " " << m << " " << d << endl;
                        file.close();

                        periodDates.push_back(newDate);
                        lastPeriodDate = newDate;
                        cycleLength = calculateAverageCycleLength(periodDates);
                        cycleStdDev = calculateCycleStandardDeviation(periodDates);

                        message = "New date added.";
                        currentState = MAIN_DASHBOARD;
                    }
                }
                else
                {
                    message = "Invalid date! Please try again.";
                }
            }
            break;
        }
        
        case PHASE_RESULT:
        {
            // Draw background
            ClearBackground(softPink);

            // Draw title
            DrawText("CURRENT PHASE", screenWidth / 2 - MeasureText("CURRENT PHASE", 40) / 2, 50, 40, burgundy);

            // Draw phase info
            DrawText(currentPhase.c_str(), screenWidth / 2 - MeasureText(currentPhase.c_str(), 30) / 2, 150, 30, DARKBLUE);

            // Draw diet suggestions button
            Rectangle dietBtn = {screenWidth / 2 - 150, 250, 300, 50};
            DrawRectangleRec(dietBtn, DARKPURPLE);
            DrawText("View Diet Suggestions", dietBtn.x + 30, dietBtn.y + 15, 20, WHITE);

            // Back to dashboard button
            Rectangle backBtn = {screenWidth / 2 - 100, 500, 220, 50};
            DrawRectangleRec(backBtn, chocolate);
            DrawText("Back to Dashboard", backBtn.x + backBtn.width / 2 - MeasureText("Back to Dashboard", 20) / 2, backBtn.y + 15, 20, WHITE);

            // Handle button clicks
            if (CheckCollisionPointRec(GetMousePosition(), dietBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                dietSuggestor.ShowDietPage();
            }

            if (CheckCollisionPointRec(GetMousePosition(), backBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                currentState = MAIN_DASHBOARD;
            }

            // Draw diet suggestions if active
            if (dietSuggestor.IsDietPageVisible())
            {
                dietSuggestor.DrawDietPage(currentPhase);
                dietSuggestor.Update(currentPhase); // Handles back button internally
            }
            break;
        }

        case SYMPTOM_SELECTION:
        {
            ClearBackground(softPink);

            DrawText("ENTER YOUR SYMPTOMS", screenWidth / 2 - MeasureText("ENTER YOUR SYMPTOMS", 40) / 2, 50, 40, burgundy);

            // Draw input box
            Rectangle inputBox = {screenWidth / 2 - 200, 150, 400, 50};
            DrawRectangleRec(inputBox, LIGHTGRAY);
            DrawRectangleLinesEx(inputBox, 2, DARKBLUE);

            // Handle keyboard input for text typing
            int key = GetCharPressed();
            while (key > 0)
            {
                if ((key >= 32) && (key <= 125) && (symptomTracker.userInput.size() < 100))
                    symptomTracker.userInput.push_back((char)key);
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !symptomTracker.userInput.empty())
            {
                symptomTracker.userInput.pop_back();
            }
            // Draw the input text inside the box
            DrawText(symptomTracker.userInput.c_str(), inputBox.x + 10, inputBox.y + 10, 25, BLACK);

            // Submit button
            Rectangle submitBtn = {screenWidth / 2 - 100, 230, 200, 50};
            DrawRectangleRec(submitBtn, symptomTracker.submitted ? GREEN : midnightBlue);
            DrawText("Submit", submitBtn.x + 60, submitBtn.y + 10, 30, WHITE);

            // Back button
            Rectangle backBtn = {screenWidth / 2 - 100, 300, 200, 50};
            DrawRectangleRec(backBtn, chocolate);
            DrawText("Back to Dashboard", backBtn.x + backBtn.width / 2 - MeasureText("Back to Dashboard", 20) / 2, backBtn.y + 15, 20, WHITE);

            // Handle mouse click on submit button
            if (CheckCollisionPointRec(GetMousePosition(), submitBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                symptomTracker.submitted = true;
                symptomTracker.matchedReliefs = symptomTracker.getMatchedReliefs(symptomTracker.userInput);
                currentState = SYMPTOM_RELIEF;
            }

            // Handle mouse click on back button
            if (CheckCollisionPointRec(GetMousePosition(), backBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                symptomTracker.userInput.clear();
                symptomTracker.submitted = false;
                symptomTracker.matchedReliefs.clear();
                currentState = MAIN_DASHBOARD;
            }
            break;
        }
        
        case SYMPTOM_RELIEF:
        {
            ClearBackground(softPink);
            DrawText("RELIEF SUGGESTIONS", screenWidth / 2 - MeasureText("RELIEF SUGGESTIONS", 40) / 2, 50, 40, burgundy);

            // Show user's typed symptom
            DrawText(TextFormat("For: %s", symptomTracker.userInput.c_str()),
                     screenWidth / 2 - MeasureText(symptomTracker.userInput.c_str(), 30) / 2,
                     120, 30, DARKPURPLE);

            int yPos = 180;
            if (!symptomTracker.matchedReliefs.empty())
            {
                for (const auto &tip : symptomTracker.matchedReliefs)
                {
                    DrawText(tip.c_str(), screenWidth / 2 - MeasureText(tip.c_str(), 20) / 2, yPos, 20, deepPlum);
                    yPos += 30;
                }
            }
            else
            {
                DrawText("No matching symptoms found.", screenWidth / 2 - MeasureText("No matching symptoms found.", 25) / 2, yPos, 25, RED);
            }
            // Back to symptom input button
            Rectangle backToSymptomBtn = {screenWidth / 2 - 150, 430, 300, 50};
            DrawRectangleRec(backToSymptomBtn, midnightBlue);
            DrawText("Back to Symptom Input", backToSymptomBtn.x + backToSymptomBtn.width / 2 - MeasureText("Back to Symptom Input", 20) / 2, backToSymptomBtn.y + 15, 20, WHITE);
            // Back to dashboard button
            Rectangle backBtn = {screenWidth / 2 - 100, 500, 200, 50};
            DrawRectangleRec(backBtn, chocolate);
            DrawText("Back to Dashboard", backBtn.x + backBtn.width / 2 - MeasureText("Back to Dashboard", 20) / 2, backBtn.y + 15, 20, WHITE);

            if (CheckCollisionPointRec(GetMousePosition(), backToSymptomBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                symptomTracker.submitted = false;
                symptomTracker.matchedReliefs.clear();
                currentState = SYMPTOM_SELECTION;
            }
            if (CheckCollisionPointRec(GetMousePosition(), backBtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                symptomTracker.userInput.clear();
                symptomTracker.submitted = false;
                symptomTracker.matchedReliefs.clear();
                currentState = MAIN_DASHBOARD;
            }
            break;
        }
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}