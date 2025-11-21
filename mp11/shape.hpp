/* partners: jbutl29, amart441, mgt42
 * In this program, we implemented the functionality for a base class "Shape" and its derived classes "Circle", "Rectangle", "Sphere", and "RectPrism".
 * Additionally, we implemented functions to read from a file and return a list of initialized shape pointers from the file using iterators and C++'s fstream library 
 * as well as function to search for the maximum area and volume of a single shape within the list. This involved using user-defined method functions 
 * which included operator overloading the + and - operators, getters for the parameters,
 * and functions to compute the individual areas and volumes of a shape with respect to what the shape actually was using virtual functions from the base class.
 *
 *
 *
*/
#ifndef SHAPE_H_
#define SHAPE_H_

#include<iostream>
#include<cmath>
#include<string>
#include<algorithm>
#include<list>
#include<fstream>
#include <iomanip>

using namespace std;

//Base class
//Please implement Shape's member functions
//constructor, getName()
class Shape{
public:
	//Base class' constructor should be called in derived classes'
	//constructor to initizlize Shape's private variable 
  	Shape(string name) {
		this->name_.assign(name);
	}
	
  	string getName() {
		return this->name_;

	}
	
  	virtual double getArea() const = 0;
  	virtual double getVolume() const = 0;
	
private:
  string name_;


};

//Rectangle
//Please implement the member functions of Rectangle:
//constructor, getArea(), getVolume(), operator+, operator-

template <class T>
class Rectangle : public Shape{
public:
  	Rectangle<T>(T width = 0, T length = 0):Shape("Rectangle") {
		this->width_ = width;
		this->length_ = length;
	}
	
  	double getArea() const {
		return (double) (this->width_ * this->length_);
	}
	
  	double getVolume() const {
		return 0;

	}
	
	Rectangle<T> operator + (const Rectangle<T>& rec) {
		return Rectangle<T>(this->width_ + rec.width_, this->length_ + rec.length_);
	}
	
	Rectangle<T> operator - (const Rectangle<T>& rec) {
		return Rectangle<T>(max<T>(0, this->width_ - rec.width_), max<T>(0, this->length_ - rec.length_));

	} 
	
	T getWidth() const { 
		return this->width_;

	}
	
	T getLength() const { 
		return this->length_;

	}
private:
	T width_;
        T length_;

};

//Circle
//Please implement the member functions of Circle:
//constructor, getArea(), getVolume(), operator+, operator-
//@@Insert your code here

class Circle : public Shape{
public:
  	Circle(double radius):Shape("Circle") {
		this->radius_ = radius;
	}
	
  	double getArea() const{
		return pow(this->radius_, 2)*M_PI;

	}
	
 	double getVolume() const{
		return 0;
	}
	
  	Circle operator + (const Circle& cir){
		return Circle(this->radius_ + cir.radius_);
	}
	
	Circle operator - (const Circle& cir){
		return Circle(max<double>(0, this->radius_ - cir.radius_));

	} 

	double getRadius() const {
		return this->radius_; 

	}
	
private:
	double radius_;

};



//Sphere
//Please implement the member functions of Sphere:
//constructor, getArea(), getVolume(), operator+, operator-
//@@Insert your code here

class Sphere : public Shape{
public:
  	Sphere(double radius):Shape("Sphere") {
		this->radius_ = radius;

	}

  	double getVolume() const {
		return 4*M_PI*pow(this->radius_, 3)/3;

	}	
	
  	double getArea() const {
		return 4*M_PI*pow(this->radius_, 2);

	}

	Sphere operator + (const Sphere& sph) {
		return Sphere(this->radius_ + sph.radius_);
	}

	Sphere operator - (const Sphere& sph) {
                return Sphere(max<double>(0, this->radius_ - sph.radius_));

	} 
	
	double getRadius() const {
		return this->radius_;

	}

private:
	double radius_;

};

//Rectprism
//Please implement the member functions of RectPrism:
//constructor, getArea(), getVolume(), operator+, operator-
//@@Insert your code here
class RectPrism : public Shape{
public:
  	RectPrism(double width, double length, double height):Shape("RectPrism") {
		this->length_ = length;
		this->width_ = width;
		this->height_ = height;
	}
	
  	double getVolume() const {
		return this->width_*this->length_*this->height_;

	}
  	
	double getArea() const {
		return 2*(this->width_*this->length_ + this->width_*this->height_ + this->length_*this->height_);

	}
	
	RectPrism operator + (const RectPrism& rectp){
		return RectPrism(this->width_ + rectp.width_, this->length_ + rectp.length_, this->height_ + rectp.height_);

	}
	
	RectPrism operator - (const RectPrism& rectp){
		return RectPrism(max<double>(0, this->width_ - rectp.width_), max<double>(0, this->length_ - rectp.length_), max<double>(0, this->height_ - rectp.height_));

	}	
	
	double getWidth() const { 
		return this->width_;

	}
	
	double getLength() const { 
		return this->length_;

	}
	
	double getHeight() const { 
		return this->height_;

	}
  
private:
  	double length_;
  	double width_;
  	double height_;

};

// Read shapes from test.txt and initialize the objects
// Return a list of pointers that points to the objects 
static list<Shape*> CreateShapes(char* file_name) {
	int size;	// size and parameters (or dimensions)
	double p1, p2, p3;
	string name;
	fstream infile;
	Shape* shape_ptr;

	list<Shape*>::iterator shape;

	// Open file
	infile.open(file_name);

	// See file size;

	infile >> size;
	static list<Shape*> shapes(size);
	shape = shapes.begin();

	// Loop for initializing shape pointers
	while (size) {
		infile >> name;

		if (infile.eof()) { break; }
		
		if (name == "Circle") {
			infile >> p1;
			shape_ptr = new Circle(p1);
		}
		else if (name == "Sphere") {
			infile >> p1;
			shape_ptr = new Sphere(p1);
		}
		else if (name == "Rectangle") {
			infile >> p1 >> p2;
			//cout << p1 << " " << p2;
			shape_ptr = new Rectangle(p1, p2);
		}
		else if (name == "RectPrism") {
			infile >> p1 >> p2 >> p3;
			shape_ptr = new RectPrism(p1, p2, p3);
		}
		// Append shape to list
		// shapes.push_back(shape_ptr);
		if (shape != shapes.end()) {
		*shape = shape_ptr;
		shape++;
		}
		size--;
	}
	// Check if list is empty
	infile.close();

	return shapes;
}

// call getArea() of each object 
// return the max area
static double MaxArea(list<Shape*> shapes){
	double max_area = 0;
	list<Shape*>::iterator shape;
	shape = shapes.begin();

	// Set first element as max
	max_area = (*shape)->getArea();

	for (shape = shapes.begin(); shape != shapes.end(); shape++) {
	// Iterate through list of shape pointers
		if ((*shape)->getArea() > max_area) {
			max_area = (*shape)->getArea();
		}
	}

	return (double) max_area;
}

// call getVolume() of each object 
// return the max volume
static double MaxVolume(list<Shape*> shapes){
	double max_volume = 0;
	list<Shape*>::iterator shape;
	shape = shapes.begin();
	max_volume = (*shape)->getVolume();

        for (shape = shapes.begin(); shape != shapes.end(); shape++) {
        // Iterate through list of shape pointers
		if ((*shape)->getVolume() > max_volume) {
                        max_volume = (*shape)->getVolume();
                }
        }

	return (double) max_volume;
}
#endif

