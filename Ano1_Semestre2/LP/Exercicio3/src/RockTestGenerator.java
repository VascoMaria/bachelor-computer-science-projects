
import java.io.FileNotFoundException;
import java.io.PrintWriter;

public class RockTestGenerator {

    /**
     * Generates a rock analysis test and writes it to a file
     *
     * @param numberOfPieces number of pieces to split the original rock
     * @param width          width of the original rock
     * @param height         height of the original rock
     * @param fileOut        filename to write the .rock test
     * @requires para completar
     * @throws FileNotFoundException
     */
    public static void generateToFile(int numberOfPieces, int width, int height, String fileOut)
	    throws FileNotFoundException {
	String rockFile = generate(numberOfPieces, width, height);
	PrintWriter writer = new PrintWriter(fileOut);
	writer.println(rockFile);
	writer.close();
    }

}
