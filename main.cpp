#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <string>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
using namespace std;

struct City {
    string name, state;
    double lat, lon;
    int airport;
};

struct Edge {
    string to, mode;
    int distance, time, cost;
};

vector<City> cities = {
    {"Delhi","Delhi",28.6139,77.209,1},
    {"Mumbai","Maharashtra",19.076,72.8777,1},
    {"Pune","Maharashtra",18.5204,73.8567,1},
    {"Nagpur","Maharashtra",21.1458,79.0882,1},
    {"Aurangabad","Maharashtra",19.8762,75.3433,1},
    {"Nashik","Maharashtra",19.9975,73.7898,1},
    {"Jaipur","Rajasthan",26.9124,75.7873,1},
    {"Udaipur","Rajasthan",24.5854,73.7125,1},
    {"Jodhpur","Rajasthan",26.2389,73.0243,1},
    {"Kota","Rajasthan",25.2138,75.8648,0},
    {"Bikaner","Rajasthan",28.0229,73.3119,1},
    {"Ahmedabad","Gujarat",23.0225,72.5714,1},
    {"Surat","Gujarat",21.1702,72.8311,1},
    {"Vadodara","Gujarat",22.3072,73.1812,1},
    {"Rajkot","Gujarat",22.3039,70.8022,1},
    {"Bhuj","Gujarat",23.2419,69.6669,1},
    {"Bangalore","Karnataka",12.9716,77.5946,1},
    {"Mysuru","Karnataka",12.2958,76.6394,1},
    {"Mangalore","Karnataka",12.9141,74.856,1},
    {"Hubballi","Karnataka",15.3647,75.124,1},
    {"Belagavi","Karnataka",15.8497,74.4977,1},
    {"Chennai","Tamil Nadu",13.0827,80.2707,1},
    {"Coimbatore","Tamil Nadu",11.0168,76.9558,1},
    {"Madurai","Tamil Nadu",9.9252,78.1198,1},
    {"Tiruchirappalli","Tamil Nadu",10.7905,78.7047,1},
    {"Salem","Tamil Nadu",11.6643,78.146,1},
    {"Hyderabad","Telangana",17.385,78.4867,1},
    {"Warangal","Telangana",17.9689,79.5941,0},
    {"Nizamabad","Telangana",18.6725,78.0941,0},
    {"Karimnagar","Telangana",18.4386,79.1288,0},
    {"Vijayawada","Andhra Pradesh",16.5062,80.648,1},
    {"Visakhapatnam","Andhra Pradesh",17.6868,83.2185,1},
    {"Tirupati","Andhra Pradesh",13.6288,79.4192,1},
    {"Rajahmundry","Andhra Pradesh",17.0005,81.804,1},
    {"Kurnool","Andhra Pradesh",15.8281,78.0373,1},
    {"Kochi","Kerala",9.9312,76.2673,1},
    {"Thiruvananthapuram","Kerala",8.5241,76.9366,1},
    {"Kozhikode","Kerala",11.2588,75.7804,1},
    {"Kannur","Kerala",11.8745,75.3704,1},
    {"Alappuzha","Kerala",9.4981,76.3388,0},
    {"Kolkata","West Bengal",22.5726,88.3639,1},
    {"Siliguri","West Bengal",26.7271,88.3953,1},
    {"Durgapur","West Bengal",23.5204,87.3119,1},
    {"Asansol","West Bengal",23.6739,86.9524,0},
    {"Lucknow","Uttar Pradesh",26.8467,80.9462,1},
    {"Varanasi","Uttar Pradesh",25.3176,82.9739,1},
    {"Agra","Uttar Pradesh",27.1767,78.0081,1},
    {"Kanpur","Uttar Pradesh",26.4499,80.3319,1},
    {"Prayagraj","Uttar Pradesh",25.4358,81.8463,1},
    {"Gorakhpur","Uttar Pradesh",26.7606,83.3732,1},
    {"Patna","Bihar",25.5941,85.1376,1},
    {"Gaya","Bihar",24.7914,85.0002,1},
    {"Muzaffarpur","Bihar",26.1209,85.3647,0},
    {"Bhagalpur","Bihar",25.2425,86.9842,0},
    {"Bhopal","Madhya Pradesh",23.2599,77.4126,1},
    {"Indore","Madhya Pradesh",22.7196,75.8577,1},
    {"Gwalior","Madhya Pradesh",26.2183,78.1828,1},
    {"Jabalpur","Madhya Pradesh",23.1815,79.9864,1},
    {"Ujjain","Madhya Pradesh",23.1765,75.7885,0},
    {"Raipur","Chhattisgarh",21.2514,81.6296,1},
    {"Bilaspur","Chhattisgarh",22.0797,82.1409,1},
    {"Durg","Chhattisgarh",21.1904,81.2849,0},
    {"Jagdalpur","Chhattisgarh",19.0748,82.0086,1},
    {"Bhubaneswar","Odisha",20.2961,85.8245,1},
    {"Cuttack","Odisha",20.4625,85.8828,0},
    {"Rourkela","Odisha",22.2604,84.8536,1},
    {"Sambalpur","Odisha",21.4669,83.9812,0},
    {"Ranchi","Jharkhand",23.3441,85.3096,1},
    {"Jamshedpur","Jharkhand",22.8046,86.2029,1},
    {"Dhanbad","Jharkhand",23.7957,86.4304,0},
    {"Deoghar","Jharkhand",24.4828,86.6958,1},
    {"Chandigarh","Chandigarh",30.7333,76.7794,1},
    {"Amritsar","Punjab",31.634,74.8723,1},
    {"Ludhiana","Punjab",30.901,75.8573,1},
    {"Jalandhar","Punjab",31.326,75.5762,0},
    {"Patiala","Punjab",30.3398,76.3869,0},
    {"Gurugram","Haryana",28.4595,77.0266,0},
    {"Faridabad","Haryana",28.4089,77.3178,0},
    {"Hisar","Haryana",29.1492,75.7217,1},
    {"Karnal","Haryana",29.6857,76.9905,0},
    {"Dehradun","Uttarakhand",30.3165,78.0322,1},
    {"Haridwar","Uttarakhand",29.9457,78.1642,0},
    {"Nainital","Uttarakhand",29.3919,79.4542,0},
    {"Pantnagar","Uttarakhand",29.0334,79.4737,1},
    {"Shimla","Himachal Pradesh",31.1048,77.1734,1},
    {"Dharamshala","Himachal Pradesh",32.219,76.3234,1},
    {"Kullu","Himachal Pradesh",31.9579,77.1095,1},
    {"Mandi","Himachal Pradesh",31.7087,76.932,0},
    {"Srinagar","Jammu and Kashmir",34.0837,74.7973,1},
    {"Jammu","Jammu and Kashmir",32.7266,74.857,1},
    {"Leh","Ladakh",34.1526,77.5771,1},
    {"Kargil","Ladakh",34.5539,76.1349,0},
    {"Guwahati","Assam",26.1445,91.7362,1},
    {"Dibrugarh","Assam",27.4728,94.912,1},
    {"Silchar","Assam",24.8333,92.7789,1},
    {"Jorhat","Assam",26.7509,94.2037,1},
    {"Shillong","Meghalaya",25.5788,91.8933,1},
    {"Tura","Meghalaya",25.5148,90.2026,0},
    {"Imphal","Manipur",24.817,93.9368,1},
    {"Aizawl","Mizoram",23.7271,92.7176,1},
    {"Agartala","Tripura",23.8315,91.2868,1},
    {"Kohima","Nagaland",25.6751,94.1086,0},
    {"Dimapur","Nagaland",25.9091,93.7266,1},
    {"Itanagar","Arunachal Pradesh",27.0844,93.6053,1},
    {"Pasighat","Arunachal Pradesh",28.0663,95.3268,1},
    {"Gangtok","Sikkim",27.3314,88.6138,1},
    {"Panaji","Goa",15.4909,73.8278,1},
    {"Vasco da Gama","Goa",15.386,73.844,1},
    {"Margao","Goa",15.2993,74.124,0},
    {"Port Blair","Andaman and Nicobar",11.6234,92.7265,1},
    {"Puducherry","Puducherry",11.9416,79.8083,1},
};

map<string, City> cityInfo;
map<string, vector<Edge>> graph;

double rad(double x) { return x * 3.14159265358979323846 / 180.0; }

int haversine(double lat1, double lon1, double lat2, double lon2) {
    double R = 6371.0;
    double dLat = rad(lat2-lat1);
    double dLon = rad(lon2-lon1);
    double a = sin(dLat/2)*sin(dLat/2) + cos(rad(lat1))*cos(rad(lat2))*sin(dLon/2)*sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return (int)round(R*c);
}

void addRoute(string a, string b, string mode) {
    if(cityInfo.find(a)==cityInfo.end() || cityInfo.find(b)==cityInfo.end()) return;
    int direct = haversine(cityInfo[a].lat, cityInfo[a].lon, cityInfo[b].lat, cityInfo[b].lon);
    int distance = direct;
    int time = 1;
    int cost = 0;

    if(mode=="Flight") {
        distance = direct;
        time = max(1, (int)round(distance / 650.0) + 2);
        cost = 2500 + distance * 4;
    } else if(mode=="Train") {
        distance = (int)round(direct * 1.18);
        time = max(1, (int)round(distance / 62.0));
        cost = 250 + distance * 2;
    } else if(mode=="Bus") {
        distance = (int)round(direct * 1.25);
        time = max(1, (int)round(distance / 48.0));
        cost = 200 + distance * 3;
    } else {
        distance = (int)round(direct * 1.20);
        time = max(1, (int)round(distance / 55.0));
        cost = 800 + distance * 7;
    }

    graph[a].push_back({b, mode, distance, time, cost});
    graph[b].push_back({a, mode, distance, time, cost});
}

bool hasEdge(string a,string b){
    for(auto &e:graph[a]) if(e.to==b) return true;
    return false;
}

void buildGraph() {
    for(auto &c:cities) cityInfo[c.name]=c;

    // Connect each city to nearest 5 cities by road/train for a dense but optimized graph.
    for(auto &a:cities) {
        vector<pair<int,string>> nearbyRoutes;
        for(auto &b:cities) {
            if(a.name==b.name) continue;
            int d = haversine(a.lat,a.lon,b.lat,b.lon);
            nearbyRoutes.push_back({d,b.name});
        }
        sort(nearbyRoutes.begin(), nearbyRoutes.end());
        int limit = min(5, (int)nearbyRoutes.size());
        for(int i=0;i<limit;i++) {
            if(!hasEdge(a.name, nearbyRoutes[i].second)) {
                string mode = nearbyRoutes[i].first < 280 ? "Bus" : "Train";
                addRoute(a.name, nearbyRoutes[i].second, mode);
            }
        }
    }

    // Airport-to-airport flight network: connect metro/airport cities to nearest 10 airports.
    for(auto &a:cities) {
        if(!a.airport) continue;
        vector<pair<int,string>> airportRoutes;
        for(auto &b:cities) {
            if(a.name==b.name || !b.airport) continue;
            int d = haversine(a.lat,a.lon,b.lat,b.lon);
            airportRoutes.push_back({d,b.name});
        }
        sort(airportRoutes.begin(), airportRoutes.end());
        int limit = min(10, (int)airportRoutes.size());
        for(int i=0;i<limit;i++) {
            if(!hasEdge(a.name, airportRoutes[i].second) && airportRoutes[i].first > 450) addRoute(a.name, airportRoutes[i].second, "Flight");
        }
    }

    // Important direct routes.
    addRoute("Delhi","Mumbai","Flight");
    addRoute("Delhi","Bangalore","Flight");
    addRoute("Delhi","Kolkata","Flight");
    addRoute("Mumbai","Bangalore","Flight");
    addRoute("Mumbai","Goa","Train");
    addRoute("Chennai","Bangalore","Bus");
    addRoute("Hyderabad","Bangalore","Train");
    addRoute("Ahmedabad","Mumbai","Train");
    addRoute("Jaipur","Delhi","Bus");
}

int weightValue(Edge e, string type) {
    if(type=="time") return e.time;
    if(type=="cost") return e.cost;
    return e.distance;
}

string jsonEscape(string s) {
    string out="";
    for(char c:s) {
        if(c=='"') out += "\\\"";
        else if(c=='\\') out += "\\\\";
        else out += c;
    }
    return out;
}

string getCitiesJson() {
    stringstream json;
    json << "[";
    for(int i=0;i<(int)cities.size();i++) {
        json << "{\"name\":\"" << jsonEscape(cities[i].name) << "\",";
        json << "\"state\":\"" << jsonEscape(cities[i].state) << "\",";
        json << "\"airport\":" << cities[i].airport << "}";
        if(i!=(int)cities.size()-1) json << ",";
    }
    json << "]";
    return json.str();
}

string dijkstra(string src, string dest, string type, int budget) {
    map<string,int> dist,totalCost,totalDistance,totalTime;
    map<string,string> parent;
    map<string,Edge> usedEdge;

    if(cityInfo.find(src)==cityInfo.end() || cityInfo.find(dest)==cityInfo.end()) return "{\"found\":false}";

    for(auto &x:cityInfo) {
        dist[x.first]=1000000000;
        totalCost[x.first]=1000000000;
        totalDistance[x.first]=1000000000;
        totalTime[x.first]=1000000000;
    }

    dist[src]=0; totalCost[src]=0; totalDistance[src]=0; totalTime[src]=0;
    priority_queue<pair<int,string>, vector<pair<int,string>>, greater<pair<int,string>>> pq;
    pq.push({0,src});

    while(!pq.empty()) {
        auto top=pq.top(); pq.pop();
        int current=top.first;
        string city=top.second;
        if(current>dist[city]) continue;

        for(auto e:graph[city]) {
            int newCost = totalCost[city] + e.cost;
            if(budget>0 && newCost>budget) continue;

            int w=weightValue(e,type);
            if(dist[city]+w < dist[e.to]) {
                dist[e.to]=dist[city]+w;
                totalCost[e.to]=newCost;
                totalDistance[e.to]=totalDistance[city]+e.distance;
                totalTime[e.to]=totalTime[city]+e.time;
                parent[e.to]=city;
                usedEdge[e.to]=e;
                pq.push({dist[e.to],e.to});
            }
        }
    }

    if(dist[dest]==1000000000) return "{\"found\":false}";

    vector<string> path;
    string temp=dest;
    while(temp!=src) {
        path.push_back(temp);
        temp=parent[temp];
    }
    path.push_back(src);
    reverse(path.begin(),path.end());

    string modes="";
    vector<Edge> segments;
    for(int i=1;i<(int)path.size();i++) {
        Edge e=usedEdge[path[i]];
        segments.push_back(e);
        modes += e.mode;
        if(i!=(int)path.size()-1) modes += " → ";
    }

    int nights = max(1, (int)ceil(totalTime[dest]/24.0));
    int hotelBudget = nights * 1600;
    int foodBudget = ((totalTime[dest]+11)/12) * 350;
    int localTransport = (int)path.size() * 250;
    int emergencyFund = (int)round((totalCost[dest]+hotelBudget+foodBudget+localTransport)*0.10);
    int totalTripBudget = totalCost[dest]+hotelBudget+foodBudget+localTransport+emergencyFund;

    stringstream json;
    json << "{\"found\":true,";
    json << "\"distance\":" << totalDistance[dest] << ",";
    json << "\"time\":" << totalTime[dest] << ",";
    json << "\"cost\":" << totalCost[dest] << ",";
    json << "\"nights\":" << nights << ",";
    json << "\"hotelBudget\":" << hotelBudget << ",";
    json << "\"foodBudget\":" << foodBudget << ",";
    json << "\"localTransport\":" << localTransport << ",";
    json << "\"emergencyFund\":" << emergencyFund << ",";
    json << "\"totalTripBudget\":" << totalTripBudget << ",";
    json << "\"modes\":\"" << jsonEscape(modes) << "\",";
    json << "\"path\":[";
    for(int i=0;i<(int)path.size();i++) {
        json << "\"" << jsonEscape(path[i]) << "\"";
        if(i!=(int)path.size()-1) json << ",";
    }
    json << "],\"segments\":[";
    for(int i=0;i<(int)segments.size();i++) {
        json << "{\"from\":\"" << jsonEscape(path[i]) << "\",";
        json << "\"to\":\"" << jsonEscape(path[i+1]) << "\",";
        json << "\"mode\":\"" << jsonEscape(segments[i].mode) << "\",";
        json << "\"distance\":" << segments[i].distance << ",";
        json << "\"time\":" << segments[i].time << ",";
        json << "\"cost\":" << segments[i].cost << "}";
        if(i!=(int)segments.size()-1) json << ",";
    }
    json << "]}";
    return json.str();
}

string urlDecode(string s) {
    replace(s.begin(), s.end(), '+', ' ');
    string out="";
    for(int i=0;i<(int)s.size();i++) {
        if(s[i]=='%' && i+2<(int)s.size()) {
            string hex=s.substr(i+1,2);
            char ch=(char)strtol(hex.c_str(),NULL,16);
            out+=ch; i+=2;
        } else out+=s[i];
    }
    return out;
}

string getParam(string req,string key) {
    string findKey=key+"=";
    int pos=req.find(findKey);
    if(pos==-1) return "";
    pos+=findKey.length();
    int end=req.find("&",pos);
    if(end==-1) end=req.find(" ",pos);
    return urlDecode(req.substr(pos,end-pos));
}

string getContentType(string path) {
    if(path.find(".css")!=string::npos) return "text/css";
    if(path.find(".js")!=string::npos) return "application/javascript";
    if(path.find(".html")!=string::npos) return "text/html";
    return "text/plain";
}

string readFile(string path) {
    FILE *file=fopen(path.c_str(),"rb");
    if(!file) return "";
    fseek(file,0,SEEK_END);
    long size=ftell(file);
    rewind(file);
    string content(size,'\0');
    fread(&content[0],1,size,file);
    fclose(file);
    return content;
}

void sendResponse(int client,string content,string type) {
    string response="HTTP/1.1 200 OK\r\nContent-Type: "+type+"\r\nAccess-Control-Allow-Origin: *\r\nConnection: close\r\n\r\n"+content;
    send(client,response.c_str(),(int)response.size(),0);
}

void sendNotFound(int client) {
    string response="HTTP/1.1 404 Not Found\r\nContent-Type:text/plain\r\nConnection:close\r\n\r\nFile not found";
    send(client,response.c_str(),(int)response.size(),0);
}

int main() {
    buildGraph();
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    int server_fd=socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in address;
    address.sin_family=AF_INET;
    address.sin_addr.s_addr=INADDR_ANY;
    address.sin_port=htons(8080);

    if(bind(server_fd,(sockaddr*)&address,sizeof(address))==SOCKET_ERROR) {
        cout<<"Port 8080 already in use. Close old terminal first."<<endl;
        return 1;
    }

    listen(server_fd,10);
    cout<<"Smart Travel Planner V2 running!"<<endl;
    cout<<"Open: http://localhost:8080"<<endl;

    while(true) {
        int client=accept(server_fd,NULL,NULL);
        char buffer[16000]={0};
        recv(client,buffer,16000,0);
        string request(buffer);

        if(request.find("GET /api/cities")!=string::npos) {
            sendResponse(client,getCitiesJson(),"application/json");
        } else if(request.find("GET /api/route")!=string::npos) {
            string source=getParam(request,"source");
            string destination=getParam(request,"destination");
            string type=getParam(request,"type");
            string budgetStr=getParam(request,"budget");
            int budget=0;
            if(budgetStr!="") budget=stoi(budgetStr);
            sendResponse(client,dijkstra(source,destination,type,budget),"application/json");
        } else {
            string path="public/index.html";
            if(request.find("GET /style.css")!=string::npos) path="public/style.css";
            if(request.find("GET /script.js")!=string::npos) path="public/script.js";
            string content=readFile(path);
            if(content=="") sendNotFound(client);
            else sendResponse(client,content,getContentType(path));
        }

        closesocket(client);
    }

    closesocket(server_fd);
    WSACleanup();
    return 0;
}