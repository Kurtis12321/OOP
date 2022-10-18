#include "Main.h"

void main()
{
    Module module = Module("<<OO Programming>>");

    int numAssessments;
    std::cout << "Enter the number of assessments: ";
    std::cin >> numAssessments;

    for (int i = 0; i < numAssessments - 1; i++)
    {
        module.addAssessment(new Coursework, i);
    }

    module.addExam(new Exam);

    module.calculateModuleMark();
}