#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : protected Assessment 
{
public:
	void enterMark();
	void enterWeighting(double weighting);
	void enterTitle();
};

#endif