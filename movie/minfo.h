#include <iostream>
#include <string>

#include <map>
#include <list>
//#include "minfo.h"
#define MAX 5
#define SEAT 3

using namespace std;
/*****************************************************************************
							 Ticketing System								
******************************************************************************/
int custs=0;
int screens=0;
				//

class Customer;


class Screen
{
	public:
	//VARIABLES
	string movName;				//Movie name.
	string timing;				//Screening time
	int amt;					//charge of ticket	
	int seats;
//	int screeno;				//which screen
	bool if_avl;				//if tickets are full
			
	//FUNCTIONS		
	int allMov(map<string, Screen>&);				//Print all plans 
	int addMov(map<string, Screen>&);				//make plan
	int editMov(map<string, Screen>&);				//modify plan
	int delMov(map<string, Screen>&, list<Customer>&);				//delete plan
	int srchMov(map<string, Screen>&);				//show all PLANS Detils
				
	Screen()
	{
		movName="";	
	    timing="";	
		amt=0;		
        //screeno=0;	
        if_avl=0;	
	}
};

class Customer
{
	public:	
	//VARIABLES
	int cust_id;				//customer ID
	string cust_name;			//Customer name	
	string tik_no;				//ticket no.
	string movname;
		
	//FUNCTIONS	
	int allCusts(list<Customer>&);				//print all customers
	int addCust(list<Customer>& ,map<string, Screen>&);				//add new customer
	int editCust(list<Customer>&);				//edit customer details		
	int delCust(list<Customer>&);				//delete customer
	int srchId(list<Customer>&);				//search customer by customer id
	
	Customer()
	{
		cust_id=0;	
		cust_name="";
		string tik_no="";	
	}
};

/////////////////////////////////////////////////////////////////////////////////////////////////////////
map<string, Screen>::iterator mit;
list<Customer>::iterator cit;

int Screen::allMov(map<string, Screen> &map1)
{   
	if(map1.empty())
	{
		cout<<"NO MOVIES Available\n";
		return 0;
	}                                   
	cout<<"Showing all MOVIE DETAILS\n";
	int count=0;
	for(mit=map1.begin();mit!=map1.end();++mit)
	{
		cout<<"##############################################################################"<<endl;
		++count;
		cout<<"Movie "<<count<<" Name"<<" ->"<<mit->second.movName<<endl;
		cout<<"Movie Timing"<<" ->"<<mit->second.timing<<endl;
		cout<<"Movie Ticket"<<" ->"<<mit->second.amt<<endl;		
		cout<<"##############################################################################"<<endl;
		
	}
	return 1;
}                                      
int Screen::addMov(map<string, Screen> &map1)
{   
	if(map1.empty())
	{
		cout<<"NO MOVIES Available\n";
		//return 0;
	}     
	string name;
	string timi;
	
	//int amount;
	bool available;
	bool mflag=1;
	bool tflag=1;
	if(screens>=MAX)
	{
		cout<<"Max capacity \n";
		return 0;
	}
	cout<<"Enter name of movie\n";
	cin>>movName;
	/*
	while(mflag==1)	
	{
		cout<<"Enter name of movie\n";
		cin>>name;
		cout<<"name="<<name<<endl;			
		for(mit=map1.begin();mit!=map1.end();++mit)
		{
			cout<<"FOR LOOP\n";
			mflag=0;
			if(mit->first==name)
			{
				cout<<"SAME RECORD FOUND\n";
				mflag=1;
				break;
			}
		}
		if(mflag==1)
		{
			cout<<"Sorry cannot screen the same movie again\n";		
		}
		else
		{
			mflag=0;
			movName=name;
			cout<<"Movie inserted\n";
		}
		cout<<"movName	="<<movName<<endl;
	}
	*/
	
	
	while(tflag==1)	
	{
		cout<<"Enter Timing X<>Y\n";
		cin>>timi;
		//cout<<"name="<<name<<endl;
		
		if(map1.empty())
		{
			timing=timi;
			tflag=0;
		}
		for(mit=map1.begin();mit!=map1.end();++mit)
		{
			cout<<"FOR LOOP\n";
			tflag=0;
			if(mit->second.timing==timi)
			{
				cout<<"SAME RECORD FOUND\n";
				tflag=1;
				break;
			}
		}
		if(tflag==1)
		{
			cout<<"Sorry cannot screen the same movie again\n";
			
		}
		else
		{
			tflag=0;
			timing=timi;
			cout<<"TIMING inserted\n";
		}
		//cout<<"timing	="<<timing<<endl;
	}

	cout<<"Enter Pricing for "<<movName<<endl;
	cin>>amt;
	seats=5;
	map1[movName]=(*this);
	cout<<"MOVIE ADDED to the LIBRARY\n";
	return 1;
} 
                                    
int Screen::editMov(map<string, Screen>& map1)
{   
	if(map1.empty())
	{
		cout<<"NO MOVIES Available\n";
		return 0;
	}                                 
	string mname1;
	cout<<"Enter MOVIE name key to MODIFY\n";
	cin>>mname1;
	
	 if(map1.find(mname1)!=map1.end())					//if the element is found before the end of the map
	 {
		cout<<"MOVIE FOUND\n";
		cout<<"1. Movie Name"<<" ->"<<map1[mname1].movName<<endl;
		cout<<"2. Movie Timing"<<" ->"<<map1[mname1].timing<<endl;
		cout<<"3. Movie Ticket Amount"<<" ->"<<map1[mname1].amt<<endl;	
		cout<<"No. of Seats Avaialble "<<" ->"<<map1[mname1].seats<<endl;	
		int tempo=5;	
		
		while(tempo!=0)
		{
			cout<<"Enter the option to Modify or 0 to exit\n";
			cin>>tempo;
			if(tempo==1)
			{
				cout<<"Enter New MOVIE NAME\n";
				cin>>map1[mname1].movName;
			}
			else if(tempo==2)
			{
				cout<<"\nEnter New TIME\n";
				cin>>map1[mname1].timing;
			}
			else if(tempo==3)
			{
				cout<<"\nEnter New TICKET AMOUNT\n";
				cin>>map1[mname1].amt;
			}
			else
			{
				cout<<"Enter values properly\n";
			}
		}
		return 1;
	 }
	 else 
	 {
		 cout<<" : Not found"<<endl;
	 }
	return 0;	 
}                                      
int Screen::delMov(map<string, Screen> &map1, list<Customer>& cuslist1)
{   
	if(map1.empty())
	{
		cout<<"NO MOVIES Available\n";
		return 0;
	}                                  
	string mname1;
	cout<<"Enter MOVIE name key to DELETE\n";
	cin>>mname1;
	
	 if(map1.find(mname1)!=map1.end())					//if the element is found before the end of the map
	 {
		 cout<<"MOVIE FOUND\n";
		 cout<<"1. Movie Name"<<" ->"<<map1[mname1].movName<<endl;
		 cout<<"2. Movie Timing"<<" ->"<<map1[mname1].timing<<endl;
		 cout<<"3. Movie Ticket Amount"<<" ->"<<map1[mname1].amt<<endl;	
		 cout<<"No. of Seats Avaialble "<<" ->"<<map1[mname1].seats<<endl;	
		 
		 cout<<"DELETING THIS MOVIE\n"<<endl;
		 cout<<"Deleting the customers of this movie first\n"<<endl;
		 list<Customer>::iterator cit2;
		 for(cit=cuslist1.begin();cit!=cuslist1.end();++cit)
		 {
				if(cit->movname==mname1)
				{
					
					cit2=cit;
					cit=cuslist1.begin();
					cuslist1.erase(cit2);			//DELETING CUSTOMER RECORDS
					//break;
				}
		 }
		 map1.erase(mname1);						//DELETING MOVIE RECORD
		 return 1;
	 }
	 else 
	 {
		 cout<<" : Not found"<<endl;
	 }
	
	 return 0;
}  
                                  
int Screen::srchMov(map<string, Screen>& map1)
{
	if(map1.empty())
	{
		cout<<"NO MOVIES Available\n";
		return 0;
	}
	string name1;
	cout<<"Enter MOVIE name key to Search\n";
	cin>>name1;
	
	 if(map1.find(name1)!=map1.end())					//if the element is found before the end of the map
	 {
		cout<<"##############################################################################"<<endl;
		cout<<"Movie Name"<<" ->"<<map1[name1].movName<<endl;
		cout<<"Movie Timing"<<" ->"<<map1[name1].timing<<endl;
		cout<<"Movie Ticket"<<" ->"<<map1[name1].amt<<endl;	
		cout<<"No. of Seats Avaialble "<<" ->"<<map1[name1].seats<<endl;	
     // cout<<" : found : Value : "<<m[s1]<<endl;			
		//if the element is present then you can access it using the index
		cout<<"##############################################################################"<<endl;
     }
	 else 
	 {
		 cout<<" : Not found"<<endl;
	 }
	
	
//		int count=0;
//		for(mit=map1.begin();mit!=map1.end();++mit)
//		{
//			++count;	
//		}
	return 1;
}

/////////////////////////////////////////////////////////////////////////////////////////

int Customer::allCusts(list<Customer> &cuslist1)
{   
	///if(map1.empty())
	///{
	///	cout<<"NO MOVIES  so NO CUSTOMERS \n";
	///	return 0;
	///}
	if(cuslist1.empty())
	{
		cout<<"NO Customer AVAILABLE \n";
		return 0;
	}
	 
	cout<<"Showing all CUSTOMER DETAILS\n";
	int count=0;
	for(cit=cuslist1.begin();cit!=cuslist1.end();++cit)
	{
		cout<<"##############################################################################"<<endl;
		++count;
		cout<<"NAME ="<<cit->cust_name<<endl;
		cout<<"CUSTOMER ID/no. ="<<" ->"<<cit->cust_id<<endl;
		cout<<"TICKET No. ="<<" ->"<<cit->tik_no<<endl;	
		cout<<"MOVIE ="<<(*cit).movname<<endl;
		cout<<"##############################################################################"<<endl;
	}
	return 1;
}	                                 
int Customer::addCust(list<Customer> &cuslist1, map<string, Screen> &map1)
{      

	if(map1.empty())
	{
		cout<<"NO MOVIES AVAILABLE to BOOK\n";
		return 0;
	}
	if(cuslist1.empty())
	{
		cout<<"NO Customers here \n";
		//return 0;
	}
	string tic;    
	int flag=1;
	cout<<"Enter Name of Customer\n";
	cin>>cust_name;
	cout<<"Enter ID or Phone no.\n";
	cin>>cust_id;
	
	while(flag==1)	
	{
		cout<<"Enter movie to watch\n";
		cin>>tic;
		
		for(mit=map1.begin();mit!=map1.end();++mit)
		{
			//cout<<"FOR LOOP\n";
			flag=0;
			//cout<<"==========Show name="<<mit->first<<endl;;
			//cout<<"=======entered movie="<<tic<<endl;
			if(mit->first==tic)
			{
				
				cout<<"MOVIE AVAILABLE\n";
				cout<<"No. of SEATS avalialble ="<<mit->second.seats<<endl;
				if(mit->second.seats<=0)
				{
					cout<<"NO SEATS AVAILABLE\n";
					flag=0;
					return 0;
					
				}
				if(mit->second.seats>0)					//seats are Available
				{
					movname=tic;
					cout<<"BOOKING TICKET for "<<movname<<endl;
					
					tik_no=movname.substr(0,3)+"00"+to_string(mit->second.seats);
					mit->second.seats--;
					cout<<"No. of SEATS avalialble ="<<mit->second.seats<<endl;
					cout<<"ticket no="<<tik_no<<endl;
					cuslist1.push_back(*this);
					flag=0;
				//}
			break;
				}
			}
		/*	else
			{	//for choosing which movie to watch
				cout<<"SORRY this movie is notAVAILABLE"<<endl;
				cout<<"THE MOVIEs that are AVAILABLE\n";
				int count=0;
				for(mit=map1.begin();mit!=map1.end();++mit)
				{
					++count;
					cout<<count<<". "<<mit->second.movName<<endl;
				}
				flag=1;
				break;
			}*/
		}		
		if(flag==1)											//record not found
		{
			//cout<<"Sorry cannot screen the same movie again\n";
			cout<<"SORRY this movie is notAVAILABLE"<<endl;
				cout<<"THE MOVIEs that are AVAILABLE\n";
				int count=0;
				for(mit=map1.begin();mit!=map1.end();++mit)
				{
					++count;
					cout<<count<<". "<<mit->second.movName<<endl;
				}
			
		}
		/*
		else
		{
			flag=0;
			timing=timi;
			cout<<"TIMING inserted\n";
		}
		//cout<<"timing	="<<timing<<endl;
		*/
	}	
	return 1;
}  
                               
int Customer::editCust(list<Customer>& cuslist1)
{     
	
	if(cuslist1.empty())
	{
		cout<<"NO Customer AVAILABLE \n";
		return 0;
	}
	string name1;
	cout<<"Enter Customer to MODIFY information\n";
	cin>>name1;
	
	for(cit=cuslist1.begin();cit!=cuslist1.end();++cit)
	{
		if(name1==cit->cust_name)
		{
			//string tempmov;
			cout<<"1. NAME ="<<cit->cust_name<<endl;
			cout<<"2. CUSTOMER ID/no. ="<<" ->"<<cit->cust_id<<endl;	
			cout<<"3. MOVIE "<<(*cit).movname<<endl;
			//cit->tik_no=movname.substr(0,3)+"00"+to_string(mit->second.seats);
			//cout<<"The new Ticket Number\n";
			cout<<"TICKET No. ="<<" ->"<<cit->tik_no<<endl;	
			cout<<endl;
			cout<<"Enter New NAME\n";
			cin>>cit->cust_name;
			cout<<"Enter new Customer ID/ Phone no.\n";
			cin>>cit->cust_id;
			cout<<"CUSTOMER INFORMATION CHANGED\n";
			return 1;
		}
		else 
		{
			cout<<" : Not found Man \n"<<endl;
		}
	}
	return 0;
}
                                    
int Customer::delCust(list<Customer> &cuslist1)
{   
	if(cuslist1.empty())
	{
		cout<<"NO Customer AVAILABLE \n";
		return 0;
	}
	string name1;
	cout<<"Enter Customer NAME to DELETE\n";
	cin>>name1;
	int count=0;
	for(cit=cuslist1.begin();cit!=cuslist1.end();++cit)
	{
		if(name1==cit->cust_name)
		{
			cout<<"NAME ="<<cit->cust_name<<endl;
			cout<<"CUSTOMER ID/no. ="<<" ->"<<cit->cust_id<<endl;
			cout<<"TICKET No. ="<<" ->"<<cit->tik_no<<endl;	
		    cout<<"MOVIE ="<<(*cit).movname<<endl;
			
			cout<<"DELETING THIS CUSTOMER\n"<<endl;
			cuslist1.erase(cit);
			
			return 1; 
		}		
	}                             
	return 0;				
}   
                               
int Customer::srchId(list<Customer>& cuslist1)
{
	if(cuslist1.empty())
	{
		cout<<"NO Customer AVAILABLE \n";
		return 0;
	}
	cout<<"Showing 1 customer\n";
	string name1;
	cout<<"Enter Customer NAME to Search\n";
	cin>>name1;
	int count=0;
	for(cit=cuslist1.begin();cit!=cuslist1.end();++cit)
	{
		if(name1==cit->cust_name)
		{
			cout<<"##############################################################################"<<endl;
			cout<<"NAME ="<<cit->cust_name<<endl;
			cout<<"CUSTOMER ID/no. ="<<" ->"<<cit->cust_id<<endl;
			cout<<"TICKET No. ="<<" ->"<<cit->tik_no<<endl;	
		    cout<<"MOVIE ="<<(*cit).movname<<endl;
			cout<<"##############################################################################"<<endl;
		}		
	}
	return 1;
}

