#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

/* program that reads a csv file, parses each record, compute 
GPA outcomes and summary statistics, writes a formatted
results file 
- A short README explaining how to run, expected CSV format,
and what output files the program generates
*/
const int STUDENTS = 7; // initialize 7 students for the array
//Declare functions
void readRecords(string ids[], string names[], double e1[], double e2[], double final[], int& count);
void computeStudentResults(double e1[], double e2[], double final[], double avg[], char grades[], double gpa[], int count);
void writeReport(string ids[], string names[], double avg[], char grades[], double gpa[], int count);

int main(){
//Declare arrays
string ids[STUDENTS];
string names[STUDENTS];
double e1[STUDENTS], e2[STUDENTS], final[STUDENTS];
double averages[STUDENTS];
char grades[STUDENTS];
double gpaPoints[STUDENTS]; 

//Read the records off of the file

int studentCount = 0;
readRecords(ids, names, e1, e2, final, studentCount);
if (studentCount == 0) {
  cout << "Error: No data loaded." << endl;
  return 1; // returns an error if there are no students 
}
//Compute the GPA and write the report of 
computeStudentResults(e1, e2, final, averages, grades, gpaPoints, studentCount);
writeReport(ids, names, averages, grades, gpaPoints, studentCount);
cout << "Process Complete. Check report.txt for results." << endl;
return 0;
}
void readRecords(string ids[], string names[], double e1[], double e2[], double final[], int& count){
  ifstream infile("gradebook.csv"); // opens gradebook file
  if (!infile) return;// quits if file is missing
  string header, temp;
  getline(infile, header); // stores first line in header in order to skip it
  
  // Read until the end of the file
  //Code will read the file and store up until comma in ids
  while (count < STUDENTS && getline(infile, ids[count], ',')) { 
    // Get the name
    getline(infile, names[count], ',');
    //Get exams and convert to double
    getline(infile, temp, ','); 
    e1[count] = stod(temp);
    getline(infile, temp, ',');
    e2[count] = stod(temp);
    getline(infile, temp);
    final[count] = stod(temp);
    count++; // Next Row  
  }
  infile.close(); // Close file
}

void computeStudentResults(double e1[], double e2[], double final[], double avg[], char grades[], double gpa[], int count) {
  for (int i = 0; i < count; i++){
    avg[i] = (e1[i] + e2[i] + final[i]) / 3.0; // find the average
    if (avg[i] >= 90.0){
      grades[i] = 'A';
      gpa[i] = 4.0;
    } else if (avg[i] >= 80.0){
      grades[i] = 'B';
      gpa[i] = 3.0;
    } else if (avg[i] >= 70.0){
      grades[i] = 'C';
      gpa[i] = 2.0;
    } else if (avg[i] >= 60.0){
      grades[i] = 'D';
      gpa[i] = 1.0;
    } else {
grades[i] = 'F';
gpa[i] = 0.0;
    }
  }
}
void writeReport(string ids[], string names[], double avg[], char grades[], double gpa[], int count){
  ofstream outfile("report.txt"); // create report file
  if (!outfile) return;
  double totalAvg = 0, totalGPA = 0;
  double maxAvg = -1, minAvg = 101; 
  int dist[5] = {0}; //keeps track of A, B, C, D, F
  //Table header
  // setw reserves (x) amount of spaces
  outfile << left << setw(10) << "ID" << setw(20) << "Name" << setw(10) << "Average" << setw(8) << "Grade" << "GPA" << endl;
  for (int i = 0; i < count; i++){
    // output row to file
    outfile << left << setw(10) << ids[i] << setw(20) << names[i]
    << fixed << setprecision(2) << setw(10) << avg[i] << setw(8) 
    << grades[i] << gpa[i] << endl;
    //Calculate stats
    totalAvg += avg[i];
    totalGPA += gpa[i];
    if (avg[i] > maxAvg) maxAvg = avg[i];
    if (avg[i] < minAvg) minAvg = avg[i];
    if (grades[i] == 'A') dist[0]++;
    else if (grades[i] == 'B') dist[1]++;
    else if (grades[i] == 'C') dist[2]++;
    else if (grades[i] == 'D') dist[3]++;
    else dist[4]++; 
  }
  //Write summary 
  outfile << "\nSummary Statistics\n";
  outfile << "--------------------\n";
  outfile << "Class Mean Score: " << (totalAvg / count) << endl;
  outfile << "Class Mean GPA: " << (totalGPA / count) << endl;
  outfile << "Max Average: " << maxAvg << endl;
  outfile << "Min Average: " << minAvg << endl;
  outfile << "Grade Distribution: A:" << dist[0] << ", B:" << dist[1] << ", C:" << dist[2] << ", D:" << dist[3] << ", F:" << dist[4] << endl;
  outfile.close(); // closes and saves file
  cout << "Report generated successfully in report.txt." << endl;
}
