#ifndef MODULE_H
#define MODULE_H

#include "Assessment.h"
#include "Coursework.h"
#include "Exam.h"

class Module
{
private:
	double moduleMark;
	std::string moduleTitle;
	std::vector<Assessment> Assessments;

public:
	Module(std::string title);

	void addCourseworks(Coursework cw, int cwNum);
	void addExam(Exam exam);
	int calculateModuleMark();
	void displayAssessments();
};

#endif