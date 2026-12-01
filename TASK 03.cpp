#include <iostream>
#include <string>
using namespace std;

class Gradebook {
private:
    string course;
    string names[10];
    int marks[10];
    int count;

public:
    Gradebook() {
        course = "OOP";
        count = 0;
    }

    bool addStudent(string name, int mark) {
        if (count >= 10 || mark < 0 || mark > 100) {
            return false;
        }

        names[count] = name;
        marks[count] = mark;
        count++;

        return true;
    }

    string getCourse() const {
        return course;
    }
    int getCount() const {
        return count;
    }
    string getName(int i) const {
        return names[i];
    }
    int getMarks(int i) const {
        return marks[i];
    }
    double average() const {
        if (count == 0) {
            return 0;
        }
        int total = 0;
        for (int i = 0; i < count; i++) {
            total += marks[i];
        }
        return (double)total / count;
    }

    int topIndex() const {
        if (count == 0) {
            return -1;
        }

        int top = 0;

        for (int i = 1; i < count; i++) {
            if (marks[i] > marks[top]) {
                top = i;
            }
        }

        return top;
    }
};

class ReportView {
public:
    virtual void showReport(const Gradebook& g) = 0;

    virtual ~ReportView() {
    }
};

class TableView : public ReportView {
public:
    void showReport(const Gradebook& g) override {
        cout << "--- " << g.getCourse() << " (table) ---" << endl;
        for (int i = 0; i < g.getCount(); i++) {
            cout << g.getName(i) << " : "
                 << g.getMarks(i) << endl;
        }
    }
};

class ChartView : public ReportView {
public:
    void showReport(const Gradebook& g) override {
        cout << "--- " << g.getCourse()
             << " (chart, * = 10 marks) ---" << endl;

        for (int i = 0; i < g.getCount(); i++) {
            cout << g.getName(i) << " : ";
            int stars = g.getMarks(i) / 10;
            for (int j = 0; j < stars; j++) {
                cout << "*";
            }
            cout << endl;
        }
    }
};

class SummaryView : public ReportView {
public:
    void showReport(const Gradebook& g) override {
        cout << "--- " << g.getCourse()
             << " (summary) ---" << endl;
        cout << "Students: " << g.getCount() << endl;
        cout << "Average : " << g.average() << endl;
        int top = g.topIndex();
        if (top != -1) {
            cout << "Top : " << g.getName(top) << endl;
        }
    }
};

class GradeView : public ReportView {
public:
    void showReport(const Gradebook& g) override {
        cout << "--- " << g.getCourse()
             << " (grades) ---" << endl;

        for (int i = 0; i < g.getCount(); i++) {
            int mark = g.getMarks(i);
            char grade;
            if (mark >= 80) {
                grade = 'A';
            }
            else if (mark >= 70) {
                grade = 'B';
            }
            else if (mark >= 60) {
                grade = 'C';
            }
            else {
                grade = 'F';
            }
            cout << g.getName(i) << " : "
                 << grade << endl;
        }
    }
};

class ReportController {
private:
    Gradebook& model;
    ReportView* view;
public:
    ReportController(Gradebook& g) : model(g) {
        view = nullptr;
    }

    void setView(ReportView* v) {
        view = v;
    }
    void show() {
        if (view == nullptr) {
            cout << "No view selected" << endl;
        }
        else {
            view->showReport(model);
        }
    }
};

int main() {
    Gradebook book;

    book.addStudent("Ali", 78);
    book.addStudent("Sara", 91);
    book.addStudent("Omar", 55);
    book.addStudent("Hina", 66);

    TableView table;
    ChartView chart;
    SummaryView summary;

    GradeView grade;

    ReportView* views[4];

    views[0] = &table;
    views[1] = &chart;
    views[2] = &summary;
    views[3] = &grade;

    ReportController controller(book);
    controller.show();
    for (int i = 0; i < 4; i++) {
        controller.setView(views[i]);
        controller.show();
    }
    return 0;
}
