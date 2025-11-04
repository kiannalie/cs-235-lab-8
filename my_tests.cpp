//
// Created by Kiannalie Sarmiento on 3/15/22.
//
#include <iostream>
#include <vector>
#include "AugmentedIntervalTree.h"


using namespace std;

int main (){
    AugmentedIntervalTree<int> AugmentedIntervalTree;
    //AugmentedIntervalTree.add(5, 8);
    //test("is empty", AugmentedIntervalTree.is_empty(), false);
   // AugmentedIntervalTree.add(2, 5);
   // AugmentedIntervalTree.add(1, 3);
   // AugmentedIntervalTree.add(3, 8);
  //  AugmentedIntervalTree.add(7, 10);
    AugmentedIntervalTree.add(1, 3);
    cout << "to string function PRE REMOVE: "<< endl << AugmentedIntervalTree.to_string() << endl;
    AugmentedIntervalTree.remove(1, 3);
    test("remove 3",  AugmentedIntervalTree.remove(1, 3), false);
    cout << "to string function POST REMOVE: "<< endl << AugmentedIntervalTree.to_string() << endl;
  //  auto items = AugmentedIntervalTree.query(0);

 //   auto itemtwo = AugmentedIntervalTree.query(2);
  //  cout <<"this is the size: " << itemtwo.size() << endl;
 //   test("query count TEST 2: ",(int)  itemtwo.size(), 1);
 //   test("remove 3",  AugmentedIntervalTree.remove(3, 9), true);

    //test("query count",(int) 2, 1);

//    auto items = AugmentedIntervalTree.query(9);
//    test("query count",(int) items.size(), 2);
//
//    vector<int> expected = {7, 8};
//
//    for (int i = 0; i < items.size(); i++) {
//        cout << "query item" << items[i] <<  expected[i]<< endl;
//       // test("query item", items[i], expected[i]);
//    }


    //AugmentedIntervalTree.add(6, 7);
    //cout << "to string function PRE CLEAR"<< endl << AugmentedIntervalTree.to_string() << endl;
    //AugmentedIntervalTree.clear();
   // cout << "to string function POST CLEAR "<< endl << AugmentedIntervalTree.to_string() << endl;
//    test("is empty", AugmentedIntervalTree.is_empty(), true);
    // test("remove 3",  AugmentedIntervalTree.remove(3, 12), false);
   // cout << "testing remove.......   " << endl;
   // test("remove 3",  AugmentedIntervalTree.remove(3, 9), true);
   // cout << "to string function "<< endl << AugmentedIntervalTree.to_string() << endl;


   //AugmentedIntervalTree.query(10);
   //test("query item",AugmentedIntervalTree.query(10), true);
    //AugmentedIntervalTree.remove(4, 10);

//    AugmentedIntervalTree<int> AugmentedIntervalTree;
//    test("is empty", AugmentedIntervalTree.is_empty(), true);
//
//    test("add 7", AugmentedIntervalTree.add(7, 9), true);
//   // test("add 7 dup", AugmentedIntervalTree.add(7, 9), false);
//    test("add 8", AugmentedIntervalTree.add(8, 12), true);
//    test("add 5", AugmentedIntervalTree.add(5, 13), true);
//    test("add 3", AugmentedIntervalTree.add(3, 10), true);
//   // test("add 3", AugmentedIntervalTree.remove(3, 13), true);
//   // auto items = AugmentedIntervalTree.query(9);
//  //  test("query count",(int) items.size(), 2);
// //   test("remove 3",  AugmentedIntervalTree.remove(3, 12), true);
//    test("remove 3 again", AugmentedIntervalTree.remove(5, 13), false);
////    test("remove 7", AugmentedIntervalTree.remove(7), true);
////    test("height", AugmentedIntervalTree.height(), 1);
////    test("remove 5", AugmentedIntervalTree.remove(5), true);
////    test("height", AugmentedIntervalTree.height(), 0);
////    test("remove 8", AugmentedIntervalTree.remove(8), true);
////    test("height", AugmentedIntervalTree.height(), -1);
//
//    AugmentedIntervalTree.clear();
//
////    auto items = AugmentedIntervalTree.query(9);
// //   test("query count",(int) items.size(), 2);
////For each of the following methods: ~AugmentedIntervalTree, is_empty, add, clear, query, remove
////   vector<int> expected = {7, 8};
//   //vector<Interval<T>> expected = {7, 8};
////    for (int i = 0; i < items.size(); i++) {
////        test("query item", items[i], expected[i]);
////    }
////    test("remove 3",  AugmentedIntervalTree.remove(3), true);
////    test("remove 3 again", AugmentedIntervalTree.remove(3), false);
////    test("height", AugmentedIntervalTree.height(), 1);
////    test("remove 7", AugmentedIntervalTree.remove(7), true);
////    test("height", AugmentedIntervalTree.height(), 1);
////    test("remove 5", AugmentedIntervalTree.remove(5), true);
////    test("height", AugmentedIntervalTree.height(), 0);
////    test("remove 8", AugmentedIntervalTree.remove(8), true);
////    test("height", AugmentedIntervalTree.height(), -1);
    return 0;

}

