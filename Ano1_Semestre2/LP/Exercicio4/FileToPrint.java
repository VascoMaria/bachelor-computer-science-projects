/**
 *This classe implements a file to be printed
 *
 *@author Vasco Maria fc56374
 * @author LabP team 2021
 *
 */

public class FileToPrint {
	String name; 	//name of the file
	int size;		//size of the file
	String owner;	//owner of the file
	
	/**
	 * Creates a new file
	 * @param name  of the file
	 * @param size  of the file
	 * @param owner  of the file
	 */
	FileToPrint (String name, int size, String owner ){
		this.name = name;
		this.size = size;
		this.owner = owner;
	}	
	
	/**
	 * Gets the name of the file
	 * @return name of the file
	 */
	public String getName() {
		return name;
	}
	
	/**
	 * Gets the size of the file
	 * @return size of the file
	 */
	public int getSize() {
		return size;
	}

	/**
	 * Gets the owner of the file
	 * @return owner of the file
	 */
	public String getOwner() {
		return owner;
	}
	
	/**
	 * The textual representation of the file
	 */
	@Override
	public String toString () {
		String st = "["+ name + "," + size + "," + owner + "]";
		return st;
	}

	/**
	 * equals() Duas instâncias desta classe são iguais se tiverem o mesmo nome e tamanho
	 * @return true || false se forem instâncias iguais ou nao
	 */
	@Override
	public boolean equals (Object other) {
		FileToPrint otherFile = (FileToPrint) other;
	    
		if(this.getName().equals(otherFile.getName()) && this.getSize()==otherFile.getSize()) {
			return true;
		}
	        
		else return false;
	}
		
	

}
