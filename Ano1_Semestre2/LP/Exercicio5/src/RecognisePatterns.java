import java.io.File;
import java.io.FileNotFoundException;
import java.io.PrintWriter;
import java.util.LinkedList;
import java.util.List;
import java.util.Scanner;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Class to recognise some patterns of regular expressions and to use them to analyse the
 * contents of file "in.txt"
 * 
 * @author 
 *
 */
public class RecognisePatterns {

	public static boolean isJavaClassIdentifier(String s) {

	
	}
	
	public static boolean matchTimeStampLiteral(String s) {

	
	}
	
	
	public static boolean matchListNotation(String s) {

	
	}
	
	public static List<Double> numbersInScientificNotation(String s) {

	
	}
	
	public static void main(String[] args) throws FileNotFoundException {
		Scanner in = new Scanner (new File("in.txt"));
		PrintWriter out = new PrintWriter("out.txt");

		if (in.hasNextLine()) {
			boolean isIdentifier = isJavaClassIdentifier(in.nextLine());
			out.println("Is the whole line 1 a java class identifier? " + isIdentifier );
		}
		int lineNo = 2;
		while (in.hasNextLine()) {
			String linha = in.nextLine();
			if (matchTimeStampLiteral(linha))
				out.println("Line " + lineNo + " contains at least one time stamp literal");
			if (matchListNotation(linha))
				out.println("Line " + lineNo + " contains at least one list");
			List<Double> doublesList = numbersInScientificNotation(linha);
			if (!doublesList.isEmpty()) {
				out.print("Line " + lineNo + " contains at least one number in scientific notation. ");
				out.print("List of recognised numbers: ");
				out.println(doublesList.toString());
			}
			
			lineNo++;
		}
		
		in.close();
		out.close();
	}
}
