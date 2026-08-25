#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

struct item{
   int id;
   int priority;
   string val;
};

class PersistentPriorityQueue{
private:
     vector<item> itm;
     string filename="priority_queue.dat";

     void load(){

          itm.clear();

          ifstream file(filename);
          if(!file.is_open()){
              return;
           }
          item current;
          while(file>>current.id>>current.priority>>current.val){
             itm.push_back(current);
           }
          file.close();
         }

      void save(){
           ofstream file(filename);

           for(const auto& i:itm){
              file<<i.id<< " "
                  <<i.priority<< " "
                  <<i.val<< "\n";
           }
           file.close();
       }

public:
    PersistentPriorityQueue() {
        load();
    }

    void insert(int id,int priority,const string& val) {

        load();
        itm.push_back({id, priority, val});
        save();
        cout << "Inserted successfully.\n";
    }

    void extract_min() {

        load();
        if (itm.empty()) {
            cout << "Priority queue is empty.\n";
            return;
        }

        auto it = min_element(
            itm.begin(),
            itm.end(),
            [](const item& a, const item& b) {
                return a.priority < b.priority;
            }
        );

        cout << "Extract Min: "
             << "ID=" << it->id
             << ", Priority=" << it->priority
             << ", Value=" << it->val << "\n";

        itm.erase(it);
        save();
    }

    void extract_max() {

        load();
        if (itm.empty()) {
            cout << "Priority queue is empty.\n";
            return;
        }

        auto it = max_element(
            itm.begin(),
            itm.end(),
            [](const item& a, const item& b) {
                return a.priority < b.priority;
            }
        );

        cout << "Extract Max: "
             << "ID=" << it->id
             << ", Priority=" << it->priority
             << ", Value=" << it->val << "\n";

        itm.erase(it);
        save();
    }

    void peek() {

        load();
        if (itm.empty()) {
            cout << "Priority queue is empty.\n";
            return;
        }

        auto it = min_element(
            itm.begin(),
            itm.end(),
            [](const item& a, const item& b) {
                return a.priority < b.priority;
            }
        );

        cout << "Peek: "
             << "ID=" << it->id
             << ", Priority=" << it->priority
             << ", Value=" << it->val << "\n";
    }

    void update(int id, int newPriority, const string& newValue) {

        load();
        for (auto& i: itm) {
            if (i.id == id) {
                i.priority = newPriority;
                i.val = newValue;

                save();

                cout << "Updated successfully.\n";
                return;
            }
        }

        cout << "Item not found.\n";
    }

    void delete_item(int id) {

        load();
        auto it = find_if(
            itm.begin(),
            itm.end(),
            [id](const item& current) {
                return current.id == id;
            }
        );

        if (it == itm.end()) {
            cout << "Item not found.\n";
            return;
        }

        itm.erase(it);

        save();

        cout << "Deleted successfully.\n";
    }

    bool is_empty() {
        load();
        return itm.empty();
    }
};

int main() {
    PersistentPriorityQueue pq;

    cout << "Persistent Priority Queue\n";
    cout << "-------------------------\n";

    pq.insert(1, 30, "Task_A");
    pq.insert(2, 10, "Task_B");
    pq.insert(3, 20, "Task_C");

    pq.peek();

    pq.update(1,5, "Updated_Task");

    pq.peek();

    pq.delete_item(1);

    pq.extract_min();

    pq.extract_max();

    cout << "Is Empty: "
         << (pq.is_empty() ? "Yes" : "No") << "\n";

    return 0;
}
