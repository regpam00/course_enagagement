/******************************************************************************
 * Project: Course Engagement System & Analytics Dashboard
 * Author: Regine Pamphile
 * Course: COP 1334 – Introduction to C++ Programming (Miami Dade College)
 * Description: Modular CLI application tracking 7-day student study habits 
 *              across 4 activity categories using 2D arrays, pointer 
 *              arithmetic, dynamic tier thresholds, and stream validation.
 ******************************************************************************/

#include <iostream>
#include <iomanip>

using namespace std;

// Global constants
const int DAYS = 7;
const int ACTIVITIES = 4;

// Menu constants for academic levels
const int LEVEL_ELEMENTARY = 1;
const int LEVEL_MIDDLE_SCHOOL = 2;
const int LEVEL_HIGH_SCHOOL = 3;
const int LEVEL_UNDERGRADUATE = 4;
const int LEVEL_GRADUATE = 5;
const int LEVEL_PROFESSIONAL = 6;
const int LEVEL_CERTIFICATE = 7;
const int LEVEL_NON_DEGREE = 8;

// Function prototypes
int showMenu();
int selectAcademicLevel();
void initializeMinutes(int minutes[][ACTIVITIES], int days);
void enterData(int minutes[][ACTIVITIES], int days);
void computeTotalsByActivity(const int minutes[][ACTIVITIES], int days, int* totals);
int dailyTotal(const int* oneDayRow, int activities);
int dailyScore(const int* oneDayRow, int activities);
const char* engagementLabel(int score, int academicLevel);
const char* activityName(int activityId);
const char* academicLevelName(int academicLevel);
void printActivitySummary(const int* totals, int activities, int overallTotal);
void printDailyDashboard(const int minutes[][ACTIVITIES], int days, int academicLevel);
void clearInputBuffer();

int main() 
    {
        int minutes[DAYS][ACTIVITIES];
    
        // Set default academic level to undergraduate for demonstration purposes
        int academicLevel = LEVEL_UNDERGRADUATE;
    
        // Initialize 2D array with zeros
        initializeMinutes(minutes, DAYS);
    
        cout << "=========================================\n";
        cout << "  WELCOME TO THE COURSE ENGAGEMENT SYSTEM \n";
        cout << "=========================================\n";
        academicLevel = selectAcademicLevel();
    
        int choice;
        do 
            {
                choice = showMenu();
                switch (choice) 
                    {
                        case 1:
                            enterData(minutes, DAYS);
                            break;
            
                        case 2: 
                            {
                                int totals[ACTIVITIES] = {0};
                                computeTotalsByActivity(minutes, DAYS, totals);
                
                                int overallTotal = 0;
                                for (int i = 0; i < ACTIVITIES; i++) 
                                    {
                                        overallTotal += totals[i];
                                    }
                                printActivitySummary(totals, ACTIVITIES, overallTotal);
                                break;
                            }
            
                        case 3:
                            printDailyDashboard(minutes, DAYS, academicLevel);
                            break;
            
                        case 4:
                            cout << "\nCurrent Academic Level: " << academicLevelName(academicLevel) << "\n";
                            academicLevel = selectAcademicLevel();
                            break;
            
                        case 5:
                            cout << "\nSystem shutting down. Goodbye :) !\n";
                            break;
            
                        default:
                            cout << "\nError: Invalid menu selection. Please pick options 1 to 5.\n";
                            break;
                    }
            } while (choice != 5);
    
        return 0;
    }

// Clears error flags and flushes out stray strings/symbols from stream buffer
void clearInputBuffer() 
    {
        cin.clear();
        char garbageCollector;
        while (cin.get(garbageCollector) && garbageCollector != '\n');
    }

// Main menu for engagement dashboard
int showMenu() 
    {
        int choice;
        cout << "\n=========================================\n";
        cout << "        MAIN ENGAGEMENT DASHBOARD        \n";
        cout << "=========================================\n";
        cout << "1. Enter engagement data\n";
        cout << "2. View activity totals & summaries\n";
        cout << "3. View daily performance dashboard\n";
        cout << "4. Modify your academic level profile\n";
        cout << "5. Exit application\n";
        cout << "-----------------------------------------\n";
        cout << "Select menu option [1-5]: ";
        cin >> choice;
    
        // Trap character inputs, symbols, or invalid types on the interface
        while (cin.fail()) 
            {
                clearInputBuffer();
                cout << "\nError: Numbers only. Select menu option [1-5]: ";
                cin >> choice;
            }
        clearInputBuffer();
        return choice;
    }

// Prompts user to configure their custom academic profile level safely
int selectAcademicLevel() 
    {
        int level = 0;
        while (level < 1 || level > 8) 
            {
                cout << "\nSelect Academic Track Profile:\n";
                cout << "1. Elementary School\n";
                cout << "2. Middle School\n";
                cout << "3. High School\n";
                cout << "4. Undergraduate University\n";
                cout << "5. Graduate School\n";
                cout << "6. Professional School (Law, Medicine, etc.)\n";
                cout << "7. Certificate Program\n";
                cout << "8. Non-Degree Seeking Education\n";
                cout << "Set current status profile [1-8]: ";
                cin >> level;
        
                // Catch string inputs or out-of-bounds metrics immediately
                if (cin.fail() || level < 1 || level > 8) 
                    {
                        clearInputBuffer();
                        cout << "\nInvalid tier input. Please select an option between 1 and 8.\n";
                        level = 0;
                    } 
                else 
                    {
                        clearInputBuffer();
                    }
            }
        return level;
    }

// Returns academic level names for dashboard
const char* academicLevelName(int academicLevel) 
    {
        if (academicLevel == LEVEL_ELEMENTARY)    return "Elementary School";
        if (academicLevel == LEVEL_MIDDLE_SCHOOL) return "Middle School";
        if (academicLevel == LEVEL_HIGH_SCHOOL)   return "High School";
        if (academicLevel == LEVEL_UNDERGRADUATE) return "Undergraduate University";
        if (academicLevel == LEVEL_GRADUATE)      return "Graduate School";
        if (academicLevel == LEVEL_PROFESSIONAL)  return "Professional School";
        if (academicLevel == LEVEL_CERTIFICATE)   return "Certificate Program";
        if (academicLevel == LEVEL_NON_DEGREE)    return "Non-Degree Seeker";
        return "Unknown Track";
    }

// Sets all entries in 2D array matrix to 0
void initializeMinutes(int minutes[][ACTIVITIES], int days) 
    {
        for (int d = 0; d < days; d++) 
        {
            for (int a = 0; a < ACTIVITIES; a++) 
            {
                minutes[d][a] = 0;
            }
        }
    }

// Prompts user for inputs with unit selection (minutes/hours), conversions, and type validation
void enterData(int minutes[][ACTIVITIES], int days) 
    {
        cout << "\n--- DAILY ACADEMIC TASK LOGS ---\n";
        cout << "Please enter the time spent for each academic task.\n";
    
        for (int d = 0; d < days; d++) 
            {
                cout << "\n[Day " << (d + 1) << " Inputs]\n";
                for (int a = 0; a < ACTIVITIES; a++) 
                    {
                        int loggedValue;
                        cout << " -> " << activityName(a) << " (Enter value): ";
                        cin >> loggedValue;
            
                        // TRAP: Triggers if input is NOT an integer OR if it is negative
                        while (cin.fail() || loggedValue < 0) 
                            {
                                if (cin.fail()) 
                                    {
                                        clearInputBuffer();
                                        cout << "\n Error! Invalid character or symbol entered.\n";
                                    } 
                                else 
                                    {
                                        clearInputBuffer();
                                        cout << "\n Error! Value entered cannot drop below 0.\n";
                                    }
                
                                cout << "   Re-enter " << activityName(a) << " (Enter value): ";
                                cin >> loggedValue;
                            }
                        clearInputBuffer();
            
                        // Ask the user what unit this entry represents to ensure safe calculations
                        int unitChoice = 0;
                        while (unitChoice != 1 && unitChoice != 2) 
                            {
                                cout << "Specify the time unit for this entry -> [1] Minutes  [2] Hours: ";
                                cin >> unitChoice;
                
                                if (cin.fail() || (unitChoice != 1 && unitChoice != 2)) 
                                    {
                                        clearInputBuffer();
                                        cout << "      Invalid selection. Please choose 1 or 2.\n";
                                        unitChoice = 0;
                                    } 
                                else 
                                    {
                                        clearInputBuffer();
                                    }
                            }
            
                        // Perform automatic mathematical inline conversion if Hours were chosen
                        if (unitChoice == 2) 
                            {
                                int convertedValue = loggedValue * 60;
                                cout << "      * Converted: " << loggedValue << " hour(s) -> " << convertedValue << " minutes.\n";
                                loggedValue = convertedValue;
                            }
            
                        minutes[d][a] = loggedValue;
                    }
            }
        cout << "\nSuccess: All tracking data has been calculated and stored.\n";
    }

// Sums columns to calculate totals per activity type
void computeTotalsByActivity(const int minutes[][ACTIVITIES], int days, int* totals) 
    {
        for (int a = 0; a < ACTIVITIES; a++) 
            {
                totals[a] = 0;
                for (int d = 0; d < days; d++) 
                    {
                        totals[a] += minutes[d][a];
                    }
            }
    }

// Uses continuous pointer arithmetic sequence *(oneDayRow + i)
int dailyTotal(const int* oneDayRow, int activities) 
    {
        int accumulation = 0;
        for (int i = 0; i < activities; i++) 
            {
                accumulation += *(oneDayRow + i);
            }
        return accumulation;
    }

// Score calculation formula: score = (practice + project) - (lecture + reading)
int dailyScore(const int* oneDayRow, int activities) 
    {
        if (activities < 4) return 0;
    
        int lecture  = *(oneDayRow + 0);
        int reading  = *(oneDayRow + 1);
        int practice = *(oneDayRow + 2);
        int project  = *(oneDayRow + 3);
    
        return (practice + project) - (lecture + reading);
    }

// Classifies performance thresholds scaled dynamically to custom academic profiles
const char* engagementLabel(int score, int academicLevel) 
    {
          int highThreshold = 60;
          int medThreshold = 10;
    
        // Tailored thresholds per track
        if (academicLevel == LEVEL_ELEMENTARY) 
            {
                highThreshold = 20;
                medThreshold = -10;
            } 
        else if (academicLevel == LEVEL_MIDDLE_SCHOOL) 
            {
                highThreshold = 35;
                medThreshold = -5;
            } 
        else if (academicLevel == LEVEL_HIGH_SCHOOL) 
            {
                highThreshold = 45;
                medThreshold = 0;
            } 
        else if (academicLevel == LEVEL_UNDERGRADUATE) 
            {
                highThreshold = 75;
                medThreshold = 15;
            } 
        else if (academicLevel == LEVEL_GRADUATE) 
            {
                highThreshold = 120;
                medThreshold = 40;
            } 
        else if (academicLevel == LEVEL_PROFESSIONAL) 
            {
                highThreshold = 140; // High rigorous baseline for field specializations
                medThreshold = 50;
            } 
        else if (academicLevel == LEVEL_CERTIFICATE) 
            {
                highThreshold = 50;  // Hyper-focused skill workloads
                medThreshold = 10;
            } 
        else if (academicLevel == LEVEL_NON_DEGREE) 
            {
                highThreshold = 30;  // Balanced casual learning curves
                medThreshold = -15;
            }
        if (score >= highThreshold) return "High :)";
        if (score >= medThreshold)  return "Medium :|";
        return "Low :(";
    }


// Returns task string constants
const char* activityName(int activityId) 
    {
        if (activityId == 0) return "Lecture / Videos";
        if (activityId == 1) return "Reading / Notes";
        if (activityId == 2) return "Practice / Coding";
        if (activityId == 3) return "Project Work";
        return "Unknown Task Item";
    }


// Displays clean formatted tracking metrics output
void printActivitySummary(const int* totals, int activities, int overallTotal) 
    {
        cout << "\n+-------------------------------------------------------------+\n";
        cout << "|                 SUMMARIZED ACTIVITY REPORT                  |\n";
        cout << "+-------------------------------------------------------------+\n";
        if (overallTotal == 0) 
            {
                cout << "| No metrics compiled yet. Log your active study values first.|\n";
                cout << "+-------------------------------------------------------------+\n";
                return;
            }

        for (int i = 0; i < activities; i++) 
            {
                double ratio = (totals[i] * 100.0) / overallTotal;
                cout << "| " << left << setw(20) << activityName(i)
                << " | " << right << setw(5) << totals[i] << " mins "
                << " | " << fixed << setprecision(1) << setw(5) << ratio << "%  |\n";
            }
        cout << "+-------------------------------------------------------------+\n";
        cout << "  Combined Tracked Allocation: " << overallTotal << " mins\n";
    }

// Displays engagement values based on selected academic level
void printDailyDashboard(const int minutes[][ACTIVITIES], int days, int academicLevel) 
    {
        cout << "\n+-------------------------------------------------------------+\n";
        cout << "|              DAILY ENGAGEMENT DASHBOARD                     |\n";
        cout << "| Profile Target Tier: " << left << setw(38) << academicLevelName(academicLevel) << " |\n";
        cout << "+------+-------------------+-------------------+--------------+\n";
        cout << "| Day  | Total Time (Mins) | Engagement Score  | Label Status |\n";
        cout << "+------+-------------------+-------------------+--------------+\n";
        
        for (int d = 0; d < days; d++) 
            {
                int minutesSum = dailyTotal(minutes[d], ACTIVITIES);
                int finalScore = dailyScore(minutes[d], ACTIVITIES);
                const char* label = engagementLabel(finalScore, academicLevel);
                cout << "| #" << left << setw(3) << (d + 1)
                << " | " << right << setw(17) << minutesSum
                << " | " << right << setw(17) << finalScore
                << " | " << left << setw(12) << label << " |\n";
            }
    cout << "+------+-------------------+-------------------+--------------+\n";
    }


