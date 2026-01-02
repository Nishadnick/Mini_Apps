#include<iostream>
#include<string>
#include<list>

using namespace std;

class User
{
	int usrid;		//user ID
	string usrname;		//user name
	string ppno;		//passport no.
	string flt_no;		//flight no.
	int tkt_no;		//ticket no.

};

class Flight
{
	string flt_no;		//flight no.
	int timea;		//arrival time
	int timed;		//departure time
	string src;		//source
	string dest;		//destination
	string amt;		//amount
	string if_avl=0;	//if flight available
};


int main()
{

	return 0;
}
