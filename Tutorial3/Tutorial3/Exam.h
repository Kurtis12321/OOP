#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment 
{
public:
	void enterMark(void);
	void enterWeighting(void);
	void enterTitle(void);
	void setWeighting(double);
};

#endif