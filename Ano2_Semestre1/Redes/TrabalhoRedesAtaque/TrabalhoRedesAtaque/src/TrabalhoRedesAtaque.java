import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.StringTokenizer;


public class TrabalhoRedesAtaque {
	

	
	public static void main(String[] args) throws Exception{
	
		//Reading CSV
		File fileA = new File("SYN_testing_trace.csv"); //MP3_Grupo69_A.csv
			FileReader frA = new FileReader(fileA);
		File fileB = new File("MP3_Grupo69_B.csv");
		    FileReader frB = new FileReader(fileB);
		BufferedReader brA = new BufferedReader(frA);
		BufferedReader brB = new BufferedReader(frB);
		
		
		Map<Integer,String> linhasFicheiroA = new HashMap<Integer,String>();
		Map<Integer,String> linhasFicheiroB = new HashMap<Integer,String>();
		
		int countest = 0;
		int lineNumberA = 0;
		int lineNumberB = 0;
		String lineA;
		String lineB; 
		List<String> suspeito = new ArrayList<String>();
	

		while ((lineA = brA.readLine()) != null) {
			linhasFicheiroA.put(lineNumberA, lineA);
			lineNumberA++;
		}
		
		
//		while((lineB = brB.readLine()) != null) {
//			linhasFicheiroB.put(lineNumberB, lineB);
//			lineNumberB++;
//		}
		
		
		
		
		
		
		
		for(int i = 1; i<linhasFicheiroA.size();i++) {
			String currentLinha = linhasFicheiroA.get(i);
			double time =tempoLinha(currentLinha);
			double newtime= time;
			String flag = flags(currentLinha);
			String ipSource = srcIP(currentLinha);
			String ipDestination = dstIP(currentLinha);
			
			if(flag.equals("\"0x002\"")) {
				while(newtime < time +5) {
					String currentLinha2 = linhasFicheiroA.get(i+1);
					newtime = tempoLinha(currentLinha2);
					String ipSource2 = srcIP(currentLinha2);
					String flag2 = flags(currentLinha2);
					
					if(ipSource.equals(ipSource2) && (flag2.equals(flag) ||flag2.equals("\"0x004\""))) {
						countest++;
						System.out.println(countest);
					}
						
					
					
					
					
					
				}
					
			}
			
			
			
		}
	
	}
	
	
	
	
	
	
	
	public static double tempoLinha (String linha) {
		StringTokenizer token = new StringTokenizer(linha,",");
		token.nextToken();
		String timeToken=token.nextToken();
		timeToken = timeToken.replace("\"", "");
		return Double.parseDouble(timeToken);
		
	}
	
	public static String srcIP (String line) {
		StringTokenizer st = new StringTokenizer(line, ",");
		st.nextToken();
		st.nextToken();
		return st.nextToken();
	}
	
	public static String dstIP (String line) {
		StringTokenizer st = new StringTokenizer(line, ",");
		st.nextToken();
		st.nextToken();
		st.nextToken();
		return st.nextToken();
	}
	
	public static String srcPort (String line) {
		StringTokenizer st = new StringTokenizer(line, ",");
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		return st.nextToken();
	}
	
	public static String dstPort (String line) {
		StringTokenizer st = new StringTokenizer(line, ",");
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		return st.nextToken();
	}
	
	public static String protocol (String line) {
		StringTokenizer st = new StringTokenizer(line, ",");
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		return st.nextToken();
	}
	
	public static String icmpType (String line) {
		StringTokenizer st = new StringTokenizer(line, ",");
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		return st.nextToken();
	}
	
	public static int length (String line) {
		StringTokenizer st = new StringTokenizer(line, ",");
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		return Integer.parseInt(st.nextToken());
	}
	
	public static String flags (String line) {
		StringTokenizer st = new StringTokenizer(line, ",");
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		st.nextToken();
		return st.nextToken();
	}
	
	
	
	
	
	
	
	
	
	
}
