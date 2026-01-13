import java.lang.reflect.Array;
import java.util.Iterator;
import java.util.NoSuchElementException;

/**
 * Implements a priority queue with an array of queues, one array for each priority value
 * 
 * @author Vasco Maria fc56374
 * @author LabP team 
 *
 * @param <E> type of the elements in the queue
 */

public class ArrayQueueSystem<E> implements Queue<E>, Iterable<E>{
	
	//array of queues: queue with index 0 has the highest priority
	//the priority decreases as the index increases
	
	Queue<E>[] priorityQueue;
	
	//currentPriorityQueue is the index of the queue that should be updated according to 
	//the priority policy of type E
	//The enqueue operation will enqueue the element of type E into this queue
	int currentPriority;
	
	
	@SuppressWarnings("unchecked")
	ArrayQueueSystem (int numberOfQueues){
		
		priorityQueue = (Queue<E>[]) Array.newInstance(Queue.class, numberOfQueues);
		for (int i=0; i < numberOfQueues; i++) {
			priorityQueue [i] = new ArrayQueue <E> ();
		}
		currentPriority = 0; 
	}

	/**
	 * Sets the index of the queue that will be used in the next enqueue operation
	 * 
	 * @param index of the current priority queue 
	 */
	public void setCurrentPriority (int index) {
		currentPriority = index;
	}

	
	/**
	 * Appends an element at the end of the current priority queue
	 * @requires e!=null
	 * @param f
	 */
	@Override
	public void enqueue(E elem) {
		priorityQueue [currentPriority].enqueue(elem);
		
	}
	
	/**
	 * Removes from the queue the element with the highest priority
	 */
	@Override
	public void dequeue() {
		int i=0;
		while (i< priorityQueue.length && priorityQueue[i].isEmpty())
			i++;
		if (i< priorityQueue.length) {
			priorityQueue[i].dequeue();
		}
	}
	
	/**
	 * 
	 * @requires !isEmpty()
	 * @return the element with the highest priority
	 */
	@Override
	public E front() {
		E res = null;
		int i=0;
		while (i< priorityQueue.length && priorityQueue[i].isEmpty())
			i++;
		if (i< priorityQueue.length)
			res = priorityQueue[i].front();
		return res;
	}

	/**
	 * Verifies if there is no elements in any of the queues 
	 */
	@Override
	public boolean isEmpty() {
		int i=0;
		while (i< priorityQueue.length && priorityQueue[i].isEmpty())
			i++;
		return i == priorityQueue.length;
	}

	/**
	 * Total numbers of elements in the queues 
	 */
	@Override
	public int size() {
		int total = 0;
		int i=0;
		while (i< priorityQueue.length) {
			total += priorityQueue[i].size();
			i++;
		}
		return total;
	}
	
	/**
	 * The textual representation of the ArrayQueueSystem
	 */
	@Override	
	public String toString() {
		StringBuilder sb = new StringBuilder();
		for (int i=0; i<priorityQueue.length; i++) {
			sb.append("Queue "+ i + ": "+ priorityQueue[i].toString()+ System.getProperty("line.separator"));
		}
		return sb.toString();	
	} 
	
	/**
	 * Creates an iterator for the ArrayQueueSystem
	 */
	public Iterator<E> iterator() {
		//TO DO
		return new IteratorQueueSystem();
	}


	private class IteratorQueueSystem implements Iterator<E> {
		//TO DO
		private int index = -1;
		@Override
		public boolean hasNext() {
			if(priorityQueue.length == 0 ) {
				return false;
			}
			else {
				@SuppressWarnings({ "rawtypes", "unchecked" })
				Iterator<FileToPrint> itr = new ArrayQueue.iterator();
				for(int i =0 ; i< priorityQueue.length;i++) {
					for(int j =0; j<priorityQueue[i].size();j++) {
						if(itr.hasNext()) {
							if(i ==priorityQueue.length -1 && j ==priorityQueue[i].size() -1  ) {
								return false;
							}else {
								return true;
							}
						}
					}
				}
			}
		}
			
		

		
		
		
		
		@Override
		public E next() {
			Iterator<FileToPrint> itr = new ArrayQueue.iterator();
			for(int i =0 ; i< priorityQueue.length;i++) {
				for(int j =0; j<priorityQueue[i].size();j++) {
					
					return (E) itr.next();
				}
			}
		}
		
	}

}

