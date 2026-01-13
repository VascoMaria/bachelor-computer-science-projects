
import java.io.FileNotFoundException;
import java.io.PrintWriter;
import java.util.LinkedList;
import java.util.List;
import java.util.Random;
/**
 * 
 * @author Vasco Maria fc56374
 *
 */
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
    /**
     * Este metodo a MIM so esta a dar ate ao 5 de width e 5 de height mas este metodo
     * vai fazer a rocha original decompor se em pedaços que depende do numero de numberOfPieces
     * @param numberOfPieces
     * @param width largura da rocha original ou mãe
     * @param height altura da rocha original ou mãe
     * @return devolve uma string com varias linhas que contem a largura e a alturtas dos pedaços 
     * @requires 1<=width<=1000 && 1<=height<=1000 && 1<= numberOfPieces <= min(5000000, width * height)
     */
    static String generate(int numberOfPieces, int width, int height){
    	List<Integer> ateAltura = new LinkedList<>();
		StringBuilder sb = new StringBuilder();
		sb.append(width+"\n");
		sb.append(numberOfPieces);
		int aux=1;
		int Multi=width*height;
		int Multi1 =0;
		int ultima;
		int ultimaLar=0;
		int ultimaAlt=0;
		
		int largura = 0;
		int altura = 0;
		if(width ==1 && height==1) {
			largura=1;
			altura =1;
			sb.append("\n"+largura+" "+ altura);
		}
		
		else {
		sb.append("\n"+width+" "+height/2);
		ateAltura.add(width*height/2);
		int divisor =width/2;
		while(aux<numberOfPieces) {
			 if(divisor!=1 &&(divisor*divisor)+ateAltura.get(0) < Multi) {
			sb.append("\n"+divisor+" "+ divisor);
			Multi1=divisor*divisor +ateAltura.get(0);
			ateAltura.clear();
			ateAltura.add(Multi1);
			aux++;
			}
			 else if(divisor!=1 &&ateAltura.get(0) < Multi) {
					sb.append("\n"+divisor+" "+ divisor);
					Multi1=divisor*divisor +ateAltura.get(0);
					ateAltura.clear();
					ateAltura.add(Multi1);
					divisor = divisor/2;
					aux++;
					}
			else if(divisor ==1 && ateAltura.get(0)<=Multi) {
			sb.append("\n"+divisor+" "+divisor);
			Multi1=divisor*divisor +ateAltura.get(0);
			ateAltura.clear();
			ateAltura.add(Multi1);
			aux++;
			}
			}
		} return sb.toString();
    }
       
}