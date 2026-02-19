#include "SimpleSAXParser.h"
#include "SAXParserTests.h"
#include "data.h"
#include <tuple>
#include <iostream>
#include <vector>
using namespace std;

class Observer : public SAXParserEventHandler {
 private:
    // 1st string = region name 2nd string = population info
    vector<tuple<string, int, int>> regionInfo;
    vector<string> regions;
    int level = 0;

    void populateLargerRegions() {
        int localCount = 0;
        int totalCount = 0;

        for(int i = regionInfo.size() - 1; i > 1; i--) {
            if(get<2>(regionInfo[i]) >= get<2>(regionInfo[i - 1])) {
                localCount += get<1>(regionInfo[i]);
            }
            else {
                get<1>(regionInfo[i]) = localCount;
                totalCount += localCount;
                localCount = 0;
            }
        }
        get<1>(regionInfo[1]) = localCount;
        totalCount += localCount;
        get<1>(regionInfo[0]) = totalCount;
    }

    void formatRegions() {
        for(int i = 0; i < regionInfo.size(); i++) {
            get<0>(regionInfo[i]).pop_back();
        }
    }

 public:

    void startElement(const std::string& name, std::map<std::string, std::string>& attributes) override {
        (void)name;
        string temp = "";
        // if inserting region with no population data
        if(attributes.size() == 1) {
            for(auto i : attributes) {
                regions.push_back(i.second);
                for(string j : regions) {
                    temp += j + "/";
                }
                regionInfo.push_back(make_tuple(temp, 0, level));
            }
        }
        // if inserting region with population data
        else {
            pair<string, string> info = {"", ""};
            for(auto i : attributes) {
                if(info.first == "") {
                    info.first = i.second; 
                }
                else {
                    info.second = i.second;
                }
            }
            regions.push_back(info.first);
            for(string j : regions) {
                temp += j + "/";
            }
            regionInfo.push_back(make_tuple(temp, stoi(info.second), level));
        }
        level++;
    }
    
    void characters(const std::string& data) override {
        // empty function - not needed for this data set
         (void)data;
    }
    
    void endElement(const std::string& name) override {
        (void)name;
        regions.pop_back();
        level--;
    }

    void print() {
        populateLargerRegions();
        formatRegions();
        
        for(auto info : regionInfo) {
            cout << get<0>(info) << ": " << get<1>(info) << endl;
        }
    }
};

int main() {
    Observer observer;
    parseXML(REGIONAL_DATA, observer);
    observer.print();
}