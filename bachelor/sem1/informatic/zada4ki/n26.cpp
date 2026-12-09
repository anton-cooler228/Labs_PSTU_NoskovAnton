// задача про цдаление в очереди
void Pop(Queue* queue)
{
    if (queue->head == nullptr)
        return;

    Node* temp = queue->head;
    queue->head = temp->next;

    if (queue->head == nullptr)
        queue->tail = nullptr;
    
    queue->size--;
    delete temp;
}




