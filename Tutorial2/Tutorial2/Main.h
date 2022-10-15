#ifndef MAIN_H
#define MAIN_H

#include <iostream>
#include <vector>
#include <string>

class Exam
{
private:
	std::string examTitle;
	int examMark;
	double examWeighting;

public:
	int getMark() const { return examMark; }
	double getWeighting() const { return examWeighting; }
	std::string getTitle() const { return examTitle; }

	void enterMark();
	void enterWeighting(double weighting);
	void enterTitle();
};

class Coursework
{
private:
	int courseworkMark;
	double courseworkWeighting;
	std::string courseworkTitle;
	unsigned int courseworkNumber;

public:
	int getMark() const { return courseworkMark; }
	double getWeighting() const { return courseworkWeighting; }
	std::string getTitle() const { return courseworkTitle; }

	void enterMark();
	void enterWeighting();
	void enterTitle();
	void setCourseworkNumber(unsigned int number);
};

class Module
{
private:
	double moduleMark;
	std::string moduleTitle;
	std::vector<Coursework> Courseworks;
	Exam exam;

public:
	Module(std::string title);

	void addCourseworks();
	void addExam();
	int calculateModuleMark();
};

#endif
