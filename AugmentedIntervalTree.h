//
// Created by Kiannalie Sarmiento on 3/15/22.
//

#ifndef LAB_8_AUGMENTEDINTERVALTREE_H
#define LAB_8_AUGMENTEDINTERVALTREE_H


#include <iostream>
#include <algorithm>
#include <vector>
#include "IntervalTree.h"

using namespace std;

template<class T>
class AugmentedIntervalTree : public IntervalTree<T> {
private:

public:
    AugmentedIntervalTree()  {
    }

     ~AugmentedIntervalTree() {
        clear();
    }
    void clear(){
        _clear(this->root);
    }
    void _clear(Node<T> *&node){
        //cout << "void clear ran correctly" << endl;
        if (node == NULL){
            return;
        }
        _clear(node->left);
        _clear(node->right);

        delete node;
        node = nullptr;
    }


    bool is_empty() const {
        return this->root == nullptr;
        //cout << "bool is_empty ran correctly" << endl;
        //return false;
    }
//    bool contains(Interval<T> iGroup) const{
//        if (is_empty()){
//           return false;
//        } else {
//            Node<T> *&node = node;
//            while (node !=NULL){
//                if(node->interval == iGroup ){
//                    return true;
//                    cout << "contains ran correctly: "<< endl;
//                }
//                node = node->next;
//            }
//            return false;
//        }
//
//    }
    Interval<T> _get_min_max(Interval<T> const& a,Interval<T> const& b,Interval<T> const& c){
        return Interval<T>(
                min(min(a.lower, b.lower), c.lower), max(max(a.upper, b.upper), c.upper)
        );
    }
    void _update_min_max(Node<T> *& node){
        if (node == nullptr){
            return;
        }
        node->min_max = _get_min_max(node->interval,
                                     (node->left != nullptr) ? node->left->min_max : Interval<T>(node->interval.upper, -1),
                                     (node->right != nullptr) ? node->right->min_max : Interval<T>(node->interval.upper, -1)

        );

}

//    void _update_min_max(Node<T> *& node) {
//        //cout << "updated min max" << endl;
//        if (node == nullptr) {
//            return;
//        }
//        node->min_max.upper = max(node->right->interval.upper, node->left->interval.upper);
//        node->min_max.lower = min(node->right->interval.lower, node->left->interval.lower);
// }

    bool add(T const& lower, T const& upper){
        cout << lower << upper << " add ran correctly" << endl;
        return addRec(this->root, lower, upper);
    }

    bool addRec(Node<T> *& node, T  const&  left, T  const& right){
        Interval<T> iGroup(left, right);
        if(node == nullptr){
            node = new Node<T>(iGroup);
            return true;//NEW NODE?
        }
//       if(node->interval.contains(left) && node->interval.contains(right)){
//            return false;
//       }
        if((node->interval.lower == left) && (node->interval.upper == right)){
            return false;
        }
        if( iGroup < node->interval ){ // LEFT SMALLER GOES HERE
            //cout << iGroup << " is less than " << node->interval << endl;

            bool added = addRec(node->left, left, right);
            if (added){
               _update_min_max(node);
            }
            return added;
        }
        if ( node->interval < iGroup ){ //RIGHT BIGGER GOES HERE
           // cout << iGroup << " is less than " << node->interval << endl;

            bool added = addRec(node->right, left, right);
            if (added) {
                _update_min_max(node);
            }
            return added;
        }
    };


    vector<Interval<T>> query(T const& point) const  {
        cout << point << "vector query ran correctly" << endl;

        vector<Interval<T>> points_found;
        _query(this->root, point, points_found);
       // cout << points_found << endl;
        return points_found;
    }

    //vector<Interval<T>>
    void _query(Node<T>* const& node , T const& point, vector<Interval<T>>& points_found) const  {

            if(node->left != nullptr && node->left->min_max.contains(point)){
                _query(node->left, point, points_found);
            }
            if (node->interval.contains(point)){
            points_found.push_back(node->interval);
            }

            if(node->right != nullptr && node->right->min_max.contains(point)){
                _query(node->right, point, points_found);
            }


        //else {
//            if(node->left != nullptr && node->left->min_max.contains(point)){
//                _query(node->left, point, points_found);
//            } else if(node->right != nullptr && node->right->min_max.contains(point)){
//                _query(node->right, point, points_found);
//            } else {
//                points_found.push_back(node->interval);
//            }
//        } else if (node->interval.contains(point)){
//            points_found.push_back(node->interval);
//        }
//        }




   // cout << "hi lol" << endl;

    };
// the wrong thing is to update the min-max using the min-max of the current node.
// the right thing is to update the min-max using the value interval of the current node.
// in both scenarios you use the min-max of the left and right nodes.

    bool _remove(Node<T>*& node, Interval<T> iGroup){ //
       // cout << lower << upper << " remove ran correctly" << endl;
        if (node == nullptr){
            return false;
        }
        bool removed = false;

        if (node->interval == iGroup){

            // this is the swap functionality if they have eno children or 1 child
            if(node->left == nullptr){

                auto temp = node;
                node = node->right;
                delete temp;
                removed = true;
            }
            else if(node->right == nullptr){

                auto temp = node;
                node = node->left;
                delete temp;
                removed = true;
            }
            else {
                // this is the functionality if they have 2 child aand need IOP
                // 1. get IOP value
                // 2. set as new node
                // delete the iop from left part of tree

                Interval<T> iop_value = _get_iop_value(node);
                node->interval = iop_value;
                _remove(node->left, iop_value);
                removed = true;
            }
        }
        else if (iGroup < node->interval){
            removed = _remove(node->left, iGroup);
        }
        else {
            removed = _remove(node->right, iGroup);
        }
        if (removed){
            _update_min_max(node);
        }
        return removed;
    };

    bool remove(T const& lower, T const& upper){ //
        cout << lower << upper << " remove ran correctly" << endl;
        Interval<T> iGroup(lower, upper);

        return _remove(this->root, iGroup);;
    };

    Interval<T> _get_iop_value(Node<T> * node) {
        // Will only ever call this if node->left is not null
        //  so no need to check
        auto tmp = node->left;
        while (tmp->right != nullptr) {
            tmp = tmp->right;
        }
        return tmp->interval;
    }


};


//template<class T>
//class AugmentedIntervalTree : public IntervalTree<T> {
//private:
//
//public:
//    AugmentedIntervalTree()  {
//    }
//
//     ~AugmentedIntervalTree() {
//        clear();
//    }
//    bool add(T const& lower, T const& upper){
//        return true;
//    }
//
////    int height() const {
////        return this->root == nullptr ? -1 : this->root->height;
////    }
//
////    void _update_height(Node<T> *&node) {
////        if (node == nullptr) { return; }
////        node->height = 1 + max(
////                node->left == nullptr ? -1 : node->left->height,
////                node->right == nullptr ? -1 : node->right->height
////        );
////    }
//
//    void _query(Node<T> *const &node, T const &item, vector<Interval<T>> &items_found) const {
//        if (node == nullptr) {
//            return;
//        }
//        _query(node->left, item, items_found);
//        // current node
//        if (node->interval.contains(item)){
//            items_found.push_back(node->interval);
//        }
//        _query(node->right, item, items_found);
//    }
//
//
//    void clear() override {
//        _clear(this->root);
//    }
//    void _clear(Node<T> *&node) {
//        if (node == nullptr) {
//            return;
//        }
//        _clear(node->left);
//        _clear(node->right);
//        delete node;
//    }
//    /*
//     * Returns true if there are no intervals in the tree
//     */
//    bool is_empty() const override {
//        return this->root == nullptr;
//    };
//    /*
//     * Add an interval to the tree
//     * Make sure you update the min and max bounds on each node touched!
//     */
//    bool addRec(T item)   {
//        return add(this->root, item);
//    };
//
////     bool add(Node<T> *&node, T item) {
////        if (node == nullptr) {
////            // This is the place!
////            node = new Node<T>(item);
////            return true;
////        }
////        if (node->value == item) {
////            return false;
////        } else if (item < node->value) {
////            bool added = add(node->left, item);
////            if (added) { _update_height(node); }
////            return added;
////        } else { // item > node->value
////            bool added;
////            if ((added = add(node->right, item))) { _update_height(node); }
////            return added;
////        }
////    }
//    /*
//     * Query for ALL intervals that overlap the given point
//     * The output vector must be sorted
//     * Hint: perform the binary search using an inorder traversal
//     */
//    virtual vector<Interval<T>> query(T const &item) const{
//        // Return every value that is "close" to item
//        // Define close: +/- 3 from item (inclusive)
//        vector<Interval<T>> items_found;
//        _query(this->root, item, items_found);
//        return items_found;
//    }
//
//    T const &_get_iop_value(Node<T> *const &node) {
//        // Will only ever call this if node->left is not null
//        //  so no need to check
//        auto tmp = node->left;
//        while (tmp->right != nullptr) {
//            tmp = tmp->right;
//        }
//        return tmp->value;
//    }
//    /*
//     * Remove the interval defined by the given lower and upper bounds
//     * Be sure to update the min and max bounds for each node touched!
//     */
//    bool remove(T const& lower, T const& upper) override {//override
//       // return _remove(this->root, item);
//        return 0;
//    }
//
//    bool _remove(Node<T> *&node, T item) {
//        if (node == nullptr) {
//            return false;
//        }
//        bool removed = false;
//        if (node->value == item) {
//            // have no children
//            // have one child
//            if (node->left == nullptr) {
//                auto tmp = node;
//                node = node->right;
//                delete tmp;
//                removed = true;
//            } else if (node->right == nullptr) {
//                auto tmp = node;
//                node = node->left;
//                delete tmp;
//                removed = true;
//            } else {
//                // have two children -> swap IOP value
//                // IOP is rightmost child in left branch
//                // Replace node value with IOP value
//                // Delete IOP value from left tree
//                T const &iop_value = _get_iop_value(node);
//                node->value = iop_value;
//                _remove(node->left, iop_value);
//                removed = true;
//            }
//        } else if (item < node->value) {
//            removed = _remove(node->left, item);
//        } else {
//            removed = _remove(node->right, item);
//        }
//        if (removed) {
//            _update_height(node);
//        }
//        return removed;
//    }
//
//};

#endif //LAB_8_AUGMENTEDINTERVALTREE_H
