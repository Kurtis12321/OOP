#include <iostream>
#include <chrono>

class Node
{
public:
    Node(int value, Node* nextptr = nullptr, Node* prevptr = nullptr,
         int currentpriority = 0);

    int getVal(void);

    Node* getNext(void);

    Node* getPrev(void);

    void setVal(int value);

    void setPrev(Node* prevptr);

    void setNext(Node* nextptr);

    int getPriority(void);

    void setPriority(int priority);


private:
    Node* next;
    Node* prev;
    int priority;
    int value;
};

class Stack
{
public:
    Stack(void);

    ~Stack(void);

    void Push(int value);

    Node* NodePop(void);

    int Pop(void);

private:

    Node* top;
};

class Queue
{
public:
    Queue(void);

    ~Queue(void);

    void Enqueue(int i, int priority = 0);

    int Dequeue(void);

protected:

    Node* back;
    Node* front;

private:

    virtual Node* NodeDequeue(void);
};


class Scheduler : public Queue
{
    //you can only overide PUBLIC methods from the Queue class
public:
    void Enqueue(int i, int priority = 0);
    int Dequeue(void);
private:
    //you can add private methods and attributes

    const int MAX_PRIORITY = 10; // Max allowed priority
    const int MIN_PRIORITY = 0; // Min allowed priority

    int highPriorityEventCount = 0; // will keep track of the number of events with priority 10
    const int MAX_HIGH_PRIORITY_EVENTS = 3; // maximum number of events allowed in the queue with priority 10 before aging will occur

    // lastAged will keep track of the last time the queue was aged
    // is initialized to the current time when the scheduler is created
    std::chrono::system_clock::time_point lastAged = std::chrono::system_clock::now();
    const int AGING_INTERVAL = 5; // the number of seconds between each aging event

    void Age(void); // will age all events in the queue by 1

    void SortQueue(void); // will sort the queue based on priority
    Node* MergeSort(Node* head);
    Node* Merge(Node* left, Node* right);
    Node* GetMiddle(Node* head);
    Node* GetBack();

    void CheckPriority(int priority); // will check if the priority is valid

    Node* NodeDequeue(void); //gets the node to be dequeued
};


//-------------------------------YOUR implementation goes here!!!-----------------------

//-----------------------------NODE/LINKED LIST IMPLEMENTATION--------------------------------

// Constructor - initializes the node to its specified values
Node::Node(int value, Node* nextptr, Node* prevptr, int currentpriority) {
    this->value = value;
    this->next = nextptr;
    this->prev = prevptr;
    this->priority = currentpriority;
}

// Returns the value of the node
int Node::getVal(void) {
    return this->value;
}

// Returns the next node in the list
Node* Node::getNext(void) {
    return this->next;
}

// Returns the previous node in the list
Node* Node::getPrev(void) {
    return this->prev;
}

// Sets the value of the node
void Node::setVal(int value) {
    this->value = value;
}

// Sets the previous node in the list
void Node::setPrev(Node* prevptr) {
    this->prev = prevptr;
}

// Sets the next node in the list
void Node::setNext(Node* nextptr) {
    this->next = nextptr;
}

// Returns the priority of the node
int Node::getPriority(void) {
    return this->priority;
};

// Sets the priority of the node
void Node::setPriority(int priority) {
    this->priority = priority;
};

//----------------------------------------------------------------------------
//------------------------------- STACK IMPLEMENTATION -----------------------
//----------------------------------------------------------------------------

// Constructor - initializes the stack to empty
Stack::Stack(void)
{
    this->top = nullptr;
}

// Destructor - delete all nodes in the stack
Stack::~Stack(void)
{
    // While the stack is not empty, pop the top node
    while (this->top != nullptr)
    {
        Pop();
    }
}

// Pushes a new value onto the top of the stack
void Stack::Push(int value)
{
    Node* nodeToPush = new Node(value, this->top);
    this->top = nodeToPush;
}

// Gets the node to be popped
Node* Stack::NodePop(void)
{
    Node* nodeToPop = this->top;
    this->top = this->top->getNext();
    return nodeToPop;
}

// A function to remove the top element of the stack
int Stack::Pop(void)
{
    int popVal = 0;

    // If stack is not empty then remove the top element
    if (this->top != nullptr)
    {
        popVal = this->top->getVal(); // get the value of the top element
        Node* temp = this->top; // store the top element in a temporary variable
        this->top = this->top->getNext(); // move the top pointer to the next element
        delete temp; // delete the top element
    }
    else throw "Stack is empty"; // If stack is empty then throw an exception

    return popVal;
}

//----------------------------------------------------------------------------
//------------------------------- QUEUE IMPLEMENTATION -----------------------
//----------------------------------------------------------------------------

// Queue Constructor - initializes the front and back pointers to nullptr
Queue::Queue(void)
{
    this->front = nullptr;
    this->back = nullptr;
}

// Queue destructor - deletes all nodes in the queue
Queue::~Queue(void)
{
    // while the queue is not empty, dequeue the front node and delete it
    while (this->front != nullptr)
    {
        delete NodeDequeue();
    }
}

// This function will add a new node to the back of the queue
void Queue::Enqueue(int i, int priority)
{
    // Create a new node
    Node* tmp = new Node(i, this->back, nullptr, priority);
    this->back = tmp; // Set the back of the queue to the new node

    // If the queue is empty, set the front to the new node
    if (this->front == nullptr)
    {
        this->front = this->back;
    }
    else //otherwise, set the next pointer of the node in front of the new node to the new node
    {
        tmp = this->back->getNext();
        tmp->setPrev(this->back);
    }
}

// This function will dequeue the front node and return the value held in the node
int Queue::Dequeue(void)
{
    Node* tmp = NodeDequeue(); // get the node to be dequeued
    int dequeueValue = 0; // the value to be returned

    //check that the node is not null
    if (tmp != nullptr)
    {
        dequeueValue = tmp->getVal(); // retrieve the value from the node
    }
    else throw "Queue is empty"; // throw an exception if the node is null

    // if front is null then the queue is empty
    // back should also be nullptr
    if (this->front == nullptr)
    {
        this->back = this->front;
    }

    delete tmp; // delete the temp node
    return dequeueValue; // return the value from the node
}

// Returns the node at the front of the queue to be dequeued
Node* Queue::NodeDequeue(void) {
    Node* tmp = this->front;

    // Check that the queue is not empty
    if (this->front != nullptr)
    {
        this->front = this->front->getPrev();

        // Check if the queue is now empty
        if (this->front != nullptr)
        {
            // Set the next pointer of the new front to null
            this->front->setNext(nullptr);
        }
    }
    return tmp;
}

//--------------------------------------------------------------------------------
//------------------------------- SCHEDULER IMPLEMENTATION -----------------------
//--------------------------------------------------------------------------------

// depending on your implementation you may overide any PUBLIC methods INHERITED from the Queue class
// as well as add ANY private methods in Scheduler class

// This function will enqueue a new process into the queue and place it in the correct position
// based on it's given priority.
void Scheduler::Enqueue(int processID, int priority)
{
    CheckPriority(priority); // will check if the priority is valid

    if (priority == this->MAX_PRIORITY) // if the priority is 10
    {
        this->highPriorityEventCount++; // increment the number of events with priority 10
    }

    // if the number of events with priority 10 is greater than the maximum allowed
    if (this->highPriorityEventCount > this->MAX_HIGH_PRIORITY_EVENTS)
    {
        Age(); // age all events in the queue by 1
    }

    // Create the new node to be added to the queue
    Node* newNode = new Node(processID, nullptr, nullptr, priority);

    // If the queue is empty, set the front and back to the new node
    if (this->front == nullptr)
    {
        this->front = newNode;
        this->back = newNode;
    }
    else // otherwise add the new node to its relevant place in the queue (ordered by priority)
    {
        Node* current = this->front;
        Node* prev = nullptr;

        // Loop through the queue until the current node has a lower priority than the new node
        while (current != nullptr && current->getPriority() >= priority)
        {
            prev = current;
            current = current->getNext();
        }

        // if prev is null, then the new node has the highest priority and should be added to the front of the queue
        if (prev == nullptr)
        {
            newNode->setNext(this->front);
            this->front->setPrev(newNode);
            this->front = newNode;
        }
        else // otherwise add the new node to the queue in the correct place
        {
            // set the pointers of the new node and adjust the previous node to point to the new node
            newNode->setNext(current);
            newNode->setPrev(prev);
            prev->setNext(newNode);
            // if the current node is not null, set the current node's prev to the new node
            if (current != nullptr)
            {
                current->setPrev(newNode);
            }
            else // if current is null then newNode is the new back of the queue
            {
                this->back = newNode;
            }
        }
    }
}

// Overridden from Queue class
// Function to remove the node with the highest priority from the queue
// Will remove the node and reset the front and back pointers if necessary
int Scheduler::Dequeue(void)
{
    //throw an exception if the queue is empty
    if (front == nullptr)
    {
        throw "Scheduler is empty";
    }

    // get the node to be dequeued
    Node* nodeToDequeue = NodeDequeue();

    // if the node to be dequeued has priority 10
    if (nodeToDequeue->getPriority() == this->MAX_PRIORITY)
    {
        this->highPriorityEventCount--; // decrement the number of events with priority 10
    }

    int processID = nodeToDequeue->getVal(); // get the process ID of the node to be dequeued

    delete nodeToDequeue; // delete the node
    nodeToDequeue = nullptr;

    return processID;
}

// Overridden from Queue class
// Function to get the node with the highest priority from the queue
Node* Scheduler::NodeDequeue(void)
{
    if (this->front == nullptr)
    {
        throw "Queue is empty.";
    }

    Node* nodeToDequeue = this->front;
    this->front = this->front->getNext();
    if (this->front != nullptr)
    {
        this->front->setPrev(nullptr);
    }
    else
    {
        this->back = nullptr;
    }
    return nodeToDequeue;
}

// Function to age each event in the queue by 1
// Will increment the priority of each event by 1 if the event is not the highest priority to prevent blocking
void Scheduler::Age(void)
{
    //get the current time and work out the elapsed time
    std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
    std::chrono::duration<double> timeElapsed = currentTime - this->lastAged;

    //check if it's time to age the queue
    if (timeElapsed.count() >= this->AGING_INTERVAL)
    {
        std::cout << "DEBUG:::Aging the queue" << std::endl;

        this->lastAged = currentTime; // update the lastAged time
        Node* current = this->front; // start at the front of the queue
        while (current != nullptr)
        {
            // only increase the priority if it is not already at the highest priority
            if (current->getPriority() < this->MAX_PRIORITY)
            {
                current->setPriority(current->getPriority() + 1);
            }
            current = current->getNext(); // move to the next node
        }

        // sort the queue after it's been aged
        // REMOVED: not needed as the queue will remain sorted after aging
        //SortQueue();
    }
}

// Function to sort the queue by priority
void Scheduler::SortQueue()
{
    this->front = MergeSort(this->front); // sort the queue using merge sort
    this->back = GetBack();
}

// Function to perform a merge sort on the queue
// It works by splitting the queue into two halves, sorting each half and then merging the two halves
// back together. It will recursively call itself until the queue is split into single nodes and then
// merge the nodes back together in the correct order.
Node* Scheduler::MergeSort(Node* head)
{
    if (!head || !head->getNext()) return head; // if the list is empty or only has one node, return

    Node* middle = GetMiddle(head); // get the middle node of the list
    Node* nextToMiddle = middle->getNext(); // get the node after the middle node

    middle->setNext(nullptr); // set the next of the middle node to null
    nextToMiddle->setPrev(nullptr); // set the prev of the next to middle node to null

    Node* left = MergeSort(head); // sort the left half of the list
    Node* right = MergeSort(nextToMiddle); // sort the right half of the list

    return Merge(left, right); // merge the two sorted lists and return
}

// Function to merge two sorted lists based on priority
Node* Scheduler::Merge(Node* left, Node* right)
{
    if (left == nullptr) { return right; } // if the left list is empty, return the right list
    if (right == nullptr) { return left; } // if the right list is empty, return the left list

    if (left->getPriority() < right->getPriority())
    {
        // if the left node has a lower priority than the right node,
        // set the next of the left node to the result of merging the
        // next of the left node and the right node and set the prev
        // of the result to the left node
        left->setNext(Merge(left->getNext(), right));
        left->getNext()->setPrev(left);
        left->setPrev(nullptr); // set the prev of the left node to null
        return left; // return the left node
    }
    else //otherwise do the same but with the right node
    {
        right->setNext(Merge(left, right->getNext()));
        right->getNext()->setPrev(right);
        right->setPrev(nullptr);
        return right;
    }
}

// Function to get the middle node of a list
Node* Scheduler::GetMiddle(Node* head)
{
    if (!head) return head; // if the list is empty, return

    Node* slow = head; // slow pointer | will be the middle node when the fast pointer reaches the end
    Node* fast = head; // fast pointer

    // iterate through the list until the fast pointer reaches the end
    // while the fast pointer is not null and the next of the fast pointer is not null
    while (fast->getNext() != nullptr && fast->getNext()->getNext() != nullptr)
    {
        slow = slow->getNext(); // move the slow pointer to the next node
        fast = fast->getNext()->getNext(); // move the fast pointer to the node after the next node
    }

    return slow; // return the slow pointer
}

// Function to get the node at the back of the queue
Node* Scheduler::GetBack()
{
    Node* current = this->front; // start at the front of the queue
    while (current->getNext()) // iterate through the queue until the next node is null
    {
        current = current->getNext(); // move to the next node
    }
    return current; // return the current node
}

// Function to check if the given event priority is valid
// If the priority is not valid, throw an exception
void Scheduler::CheckPriority(int priority)
{
    if (priority < this->MIN_PRIORITY || priority > this->MAX_PRIORITY) {
        throw "Invalid priority. Priority must be between 1 and 10.";
    }
}

//-------------------------------YOUR implementation ends here!!!!-----------------------