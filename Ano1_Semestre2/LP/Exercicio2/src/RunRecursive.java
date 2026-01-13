import java.util.Arrays;

/**
 * Executes some simple calls of the functions defined in class Recursive
 * 
 * @author LabP Team
 *
 **/
public class RunRecursive {
	
	public static final String EOL = System.getProperty("line.separator");

	/**
	 * Executes some calls to test the functions of the class Recursive
	 *  
	 */
	public static void main(String[] args) {
		
		System.out.println("BEGIN" + EOL);
		
		int naturalNumber = 14;
		long prod = Recursive.product(naturalNumber);
		System.out.println("Product of the first "+ naturalNumber+ " natural numbers = "+ prod + EOL);
		
		int digits = Recursive.numberDigits(naturalNumber);
		System.out.println("Number of digits in "+ naturalNumber+ " = "+ digits + EOL);
		
		int[] values1 = {5, -7, 3, 5, 10, -11, 14, 3};
		int[] interval = Recursive.minimumMaximum(values1);
		System.out.println("Values in array "+ Arrays.toString(values1)+ 
				" are contained in interval " + Arrays.toString(interval) + EOL);
		
		String s1 = "rapar";
		boolean result = Recursive.isPalindrome(s1);
		System.out.println("Is string '"+ s1 + "' a palindrome? " + result + EOL);
		
		int[] values2 = {1,0,5,7,5,13,2};
		String hist = Recursive.histogram(values2);
		System.out.println("Histogram: "+ EOL + hist);
		
		long seq = Recursive.sequence(naturalNumber);
		System.out.println("Sequence("+ naturalNumber + ") = "+ seq + EOL);
		
		System.out.println("END");
		
		}
}
	
