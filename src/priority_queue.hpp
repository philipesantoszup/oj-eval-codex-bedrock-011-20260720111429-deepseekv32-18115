#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {

template<typename T, class Compare = std::less<T>>
class priority_queue {
private:
    struct Node {
        T value;
        Node* left;
        Node* right;
        int npl; // null path length
        
        Node(const T& val) : value(val), left(nullptr), right(nullptr), npl(0) {}
        Node(T&& val) : value(std::move(val)), left(nullptr), right(nullptr), npl(0) {}
    };
    
    Node* root;
    size_t queue_size;
    Compare comp;
    
    // Helper functions
    void swap(Node*& a, Node*& b) {
        Node* temp = a;
        a = b;
        b = temp;
    }
    
    int getNpl(Node* node) const {
        return node ? node->npl : -1;
    }
    
    // Merge with exception safety
    Node* merge(Node* h1, Node* h2) {
        if (!h1) return h2;
        if (!h2) return h1;
        
        // Compare might throw - need to catch it
        bool comp_result;
        try {
            comp_result = comp(h1->value, h2->value);
        } catch (...) {
            throw runtime_error("Exception in comparison");
        }
        
        // Ensure h1 has larger root (max-heap)
        if (comp_result) {
            swap(h1, h2);
        }
        
        // Recursively merge right subtree
        h1->right = merge(h1->right, h2);
        
        // Maintain leftist property
        if (getNpl(h1->left) < getNpl(h1->right)) {
            swap(h1->left, h1->right);
        }
        
        // Update npl
        h1->npl = getNpl(h1->right) + 1;
        
        return h1;
    }
    
    Node* copyTree(Node* node) {
        if (!node) return nullptr;
        Node* new_node = new Node(node->value);
        try {
            new_node->left = copyTree(node->left);
            new_node->right = copyTree(node->right);
            new_node->npl = node->npl;
        } catch (...) {
            delete new_node;
            throw;
        }
        return new_node;
    }
    
    void clearTree(Node* node) {
        if (!node) return;
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }
    
public:
    /**
     * @brief default constructor
     */
    priority_queue() : root(nullptr), queue_size(0), comp(Compare()) {}
    
    /**
     * @brief copy constructor
     * @param other the priority_queue to be copied
     */
    priority_queue(const priority_queue &other) : root(nullptr), queue_size(other.queue_size), comp(other.comp) {
        try {
            root = copyTree(other.root);
        } catch (...) {
            clearTree(root);
            root = nullptr;
            queue_size = 0;
            throw;
        }
    }
    
    /**
     * @brief deconstructor
     */
    ~priority_queue() {
        clearTree(root);
        root = nullptr;
        queue_size = 0;
    }
    
    /**
     * @brief Assignment operator
     * @param other the priority_queue to be assigned from
     * @return a reference to this priority_queue after assignment
     */
    priority_queue &operator=(const priority_queue &other) {
        if (this == &other) return *this;
        
        Node* new_root = nullptr;
        try {
            new_root = copyTree(other.root);
        } catch (...) {
            clearTree(new_root);
            throw;
        }
        
        clearTree(root);
        root = new_root;
        queue_size = other.queue_size;
        
        return *this;
    }
    
    /**
     * @brief get the top element of the priority queue.
     * @return a reference of the top element.
     * @throws container_is_empty if empty() returns true
     */
    const T & top() const {
        if (empty()) {
            throw container_is_empty();
        }
        return root->value;
    }
    
    /**
     * @brief push new element to the priority queue.
     * @param e the element to be pushed
     */
    void push(const T &e) {
        Node* new_node = nullptr;
        try {
            new_node = new Node(e);
        } catch (...) {
            throw runtime_error("Exception in push operation");
        }
        
        Node* old_root = root;
        try {
            root = merge(old_root, new_node);
            ++queue_size;
        } catch (...) {
            // Restore original state
            root = old_root;
            delete new_node;
            throw runtime_error("Exception in push operation");
        }
    }
    
    /**
     * @brief delete the top element from the priority queue.
     * @throws container_is_empty if empty() returns true
     */
    void pop() {
        if (empty()) {
            throw container_is_empty();
        }
        
        Node* old_root = root;
        Node* left = old_root->left;
        Node* right = old_root->right;
        
        try {
            root = merge(left, right);
        } catch (...) {
            // Restore original state
            root = old_root;
            throw runtime_error("Exception in pop operation");
        }
        
        delete old_root;
        --queue_size;
    }
    
    /**
     * @brief return the number of elements in the priority queue.
     * @return the number of elements.
     */
    size_t size() const {
        return queue_size;
    }
    
    /**
     * @brief check if the container is empty.
     * @return true if it is empty, false otherwise.
     */
    bool empty() const {
        return queue_size == 0;
    }
    
    /**
     * @brief merge another priority_queue into this one.
     * The other priority_queue will be cleared after merging.
     * The complexity is at most O(logn).
     * @param other the priority_queue to be merged.
     */
    void merge(priority_queue &other) {
        if (this == &other) return;
        
        Node* old_root = root;
        Node* other_root = other.root;
        size_t old_size = queue_size;
        size_t other_size = other.queue_size;
        
        try {
            root = merge(old_root, other_root);
            queue_size = old_size + other_size;
            other.root = nullptr;
            other.queue_size = 0;
        } catch (...) {
            // Restore both queues to original state
            root = old_root;
            other.root = other_root;
            queue_size = old_size;
            other.queue_size = other_size;
            throw runtime_error("Exception in merge operation");
        }
    }
};

}

#endif
