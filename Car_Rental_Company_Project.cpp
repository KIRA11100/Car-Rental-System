#include <iostream>
#include <string>
#include <cassert>
using namespace std;
    
    
    class Person {
        
        protected:
        string name;
        string surname;
        int age;
        
        public: 
        Person(string n="Ahmed" , string sn= "Mohammed" , int a= 80){
            name=n;
            surname = sn;
            age = a;
        }
        void display(){
            cout << "Your info : \n" << "Name: \t" <<name << "surname: \t" << surname << "Age: \t" << age << endl;
        }
        string getname(){
            return name;
        }
        string getsurname(){
            return surname;
        }
         
    };
    
    class Client : public Person {
        
        private :
        int clientId;
        
        public : 
        Client (string n , string sn ,int a ,int cid = 112233 ) : Person(n,sn,a){
           clientId = cid; 
        }
        
        Client() : Person("","",0) {
            clientId = 0;
        }
        
        void displayClient(){
            display();
            cout << "Client Info : \n" << clientId << endl;
        }
        
        int getId(){
            return clientId;
        }
           
    };
    
    class Worker{
    
        protected : 
        string position;
        double salary;
        
        public :
        Worker(string p = "Director" , double s = 1110){
            
             position = p;
            salary = s ;
            
        }
        void displayWorker(){
            cout << "Worker Info : \n" << position << " , "  << salary << "$ "  <<  endl;
        }
    
    };
    
    class Employee : public Person , public Worker {
        
        public : 
        Employee(string n , string sn , int a , string p , double s) : Person(n , sn , a) , Worker(p , s) {
            
        }
        
        Employee() : Person("","",0) , Worker("",0.0) {
            
        }
            
        
        void displayEmployee(){   //تطبع لنا من كلاس بيرسون وكلاس ووركر
            display();
            displayWorker();
        }
        
    };
    
    class Car{
        
        private : 
        string licensePlate;
        string brand ;
        string model ;
        int year ;
        double dailyPrice ;
        bool available;
        
        public :
        Car(string lp = "bycicle license" , string b = "BMW" , string m = "5v" , int y = 2005 , double dp = 987.99 , bool av = true ){
            
             licensePlate = lp;
             brand = b ;
             model =m ;
             year = y;
             dailyPrice = dp;
             available = av;
            
        }
        void display(){
            cout << "Your Car Info: \n" << "licensePlate: \t" <<  licensePlate << "brand : " << brand << "model: " << model  <<  endl << "year & dailyPrice: " << year << " , " << dailyPrice << endl << "Availability: " << available << endl;
        }
        bool isAvailable(){
            return available;
        }
        void setAvailability(bool status){
            available = status;
        }
        double getPricePerDay(){  //تقارن بين السيارات عن طريق  price per day
            return dailyPrice;
        }
        string getLicensePlate(){   //تقارن بين السيارات عن طريق  LicensePlate
           return licensePlate  ;
        }
        bool operator ==(const Car& other){
            return this->licensePlate == other.licensePlate;
        }
        bool operator<(const Car& other){
            return this->dailyPrice < other.dailyPrice;
        }

        };
    
    class Agency {

        private :
        string agencyName;
        string address ;
        Car cars[50];
        Client clients[50];
        Employee employees[10];
        int carCount , clientCount , employeeCount;
        
        public :
        Agency(string name = "" , string addr = ""  ) : agencyName(name) , address(addr) {
            
            carCount = 0;
            clientCount = 0;
            employeeCount = 0;
            
        }
        void addCar(Car c){
            if(carCount < 50){
               cars[carCount] = c ;
               carCount++;
            }
            else{
                cout << "The storage is full !!! \n";
            }
        }
        void addClints(Client cl ){
            if(clientCount < 50){
                clients[clientCount] = cl ;
                clientCount++;
            }
            else{
                cout << "The number of clients reaching it‘s limit \n";
            }
        }
        void addEmployee (Employee e){
            if( employeeCount < 10 ){
                employees[employeeCount] = e;
                employeeCount++;
            }
            else{
                cout << "The Employee are full !! \n";
            }
        }
        void showAvailableCars(){
            for(int i =0 ; i< carCount ; i++){
                if(cars[i].isAvailable()){
                    cars[i].display();
                }
            }
        }
        void processRental (Client client , Car &car){    //تعرض لنا اجار 5 ايام 
            if(car.isAvailable()){
                car.setAvailability(false);
                double total = car.getPricePerDay() * 5 ;
                
                cout << "Rental Processed Successfully!" << endl;
                cout << "Client: " << client.getname() << endl;
                cout << "Car: " << car.getLicensePlate() << endl;
                cout << "Total Price for 5 days: " << total << " SAR" << endl;
            }
            else{
                cout << "Sorry, this car is not available." << endl;
            }
        }
        
    };
    
    

int main() {
    
    Agency Agency1("Saul Rentals","Buraidah");
    
    Car Car1("Yemen001","Toyota","Camry",2002,250);
    Agency1.addCar(Car1);
    
    Client customer("Yazeed","Hamoud",21,5544);
    Agency1.addClints(customer);
    
    cout << "--- Initial Invertory  ---" << endl;
    Agency1.showAvailableCars();
    
    cout<< "\n--- Processing Rental ---" << endl;
    Agency1.processRental(customer,Car1);
    
    
    cout<< "\n--- Invertory After Rental ---" << endl;
    Agency1.showAvailableCars();
    
    
    
    return 0;
}