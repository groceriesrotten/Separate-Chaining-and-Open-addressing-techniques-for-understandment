bool remove(const std::string& key) { //passt the key by constant  so not unneccesary copies are made and it saves memory
    // 1. Get the bucket (the lookup phase)
    int index = hashFunction(key);
    Node* current = table[index]; // grab head of the linked list and sets pointer current, which will serve to go down the list
    Node* prev = nullptr; // in a single list you can only move forward, if we find the node we want to delete we need to skip over it and point to the next node, so prev keeps immediately the one behind current
    // starts as nullptr cause because first node has no previous node

    // 2. Traverse the linked list
    while (current != nullptr) {
        
        // 3. Check if we found the key
        if (current->key == key) {
            
            // 4. Unlink the node
            if (prev == nullptr) {
                table[index] = current->next;// to delete we just tell the array to point directly to second node. Unlinking first node
              //CASE: 1 The node to remove is the first node in the list
            } else {
                prev->next = current->next; //take prev and tell it to skip current, instead of pointing to it. This does current -> next pointing to the element we want to remove
              //CASE2:Node to be removed is in the middle or the end of the list
            }
            
            // 5. Free the memory
            delete current; // its our responsibility to free memor. if not memoery leak
            return true; // exit the function
        }
        
        // 6. Move to the next node
        prev = current; // if current node is not one we wanted then we move prev pointer up to be on the current node
        current = current->next; // move current pointer to next node
    }

    return false; // if it finishes then it means key was never found so false is returned
}
