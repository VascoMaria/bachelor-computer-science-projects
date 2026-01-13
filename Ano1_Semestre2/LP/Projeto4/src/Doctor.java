import java.util.Arrays;
import java.util.LinkedList;
import java.util.List;

/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class Doctor {
	
	private int identificacao;
	private List<Patient> filaPacientesNonurgent ;
	private List<Patient> filaPacientesUrgent ;
	
	/**
	 * Doctor é um construtor que cria/representa um medico onde têm alguns atributos como a sua identificacao 
	 * as suas filas de pacientes por atender
	 * @param identificacao o seu numero no serviço de urgencia
	 * @requires identificacao>0
	 */
	public Doctor(int identificacao) {
		this.identificacao = identificacao;
		filaPacientesNonurgent = new LinkedList<>();
		filaPacientesUrgent = new LinkedList<>();
	}
	
	/**
	 * getID()  devolve a identificacao do medico
	 * @return this.identificacao
	 */
	int getID() {
		return this.identificacao;
	}
	
	/**
	 * attendanceTime() devolve o tempo total necessario para atender todos os doentes atribuidos a esse medico
	 * @return count tempo total de atendimento dos pacientes desse medico 
	 */
	 int attendanceTime() {
		 int count=0;
		 for(int i =0;i<filaPacientesUrgent.size();i++) {
			 count += this.filaPacientesUrgent.get(i).getTempoEsperado();
		 }
		 for(int i =0;i<filaPacientesNonurgent.size();i++) {
			 count += this.filaPacientesNonurgent.get(i).getTempoEsperado();
		 }
		 return count;
	 }
	 
	 /**
	  * isFree() indica se o medico nao tem nenhum doente em espera
	  * @return true se o medico nao tiver nenhum paciente nas suas filas de espera || false  se tiver algum paciente
	  */
	 boolean isFree() {
		 if(this.filaPacientesNonurgent.isEmpty() && this.filaPacientesUrgent.isEmpty()) {
			 return true;
		 }else return false;
	 }
	 
	 /**
	  * addPatient adiciona o paciente com as suas caracteristicas indicadas à lista de espera do medico consoante
	  * o seu grau de urgencia 
	  * @param patientID identificacao do paciente a ser adicionado a lista do medico
	  * @param urgency tipo de urgencia do paciente a ser adicionado a  lista do medico 
	  * @param consultationTime tempo que leva a ser tratado, o paciente a ser adicionado a lista  do medico
	  * @requires patientID>0 && consultationTime>0
	  */
	 void addPatient(int patientID, UrgencyStatus urgency, int consultationTime) {
		 Patient paciente = new Patient(patientID, urgency, consultationTime);
		 if(urgency == UrgencyStatus.URGENT) {
			 filaPacientesUrgent.add(paciente);
		 }else {
			 filaPacientesNonurgent.add(paciente);
		 }
	 }
	 
	 /**
	  * nextToAttend() devolve o identificador do proximo paciente a ser atendido e nao o remove da lista 
	  * de atendimento desse medico 
	  * @return devolve o identificador do proximo paciente a ser atendido
	  * @requires !isFree()
	  */
	 int nextToAttend() {
		if(filaPacientesUrgent.isEmpty()) {
			return filaPacientesNonurgent.get(0).getIdentificador();
		}else {
			return filaPacientesUrgent.get(0).getIdentificador();
		}
	 }
	 
	 /**
	  * dischargePatient() retira da lista de espera do medico o primeiro doente que ele ira atender em seguida
	  * e devolve o seu identificador
	  * @return identificador do paciente que ira ser atendido em seguida 
	  * @requires !isFree()
	  */
	 int dischargePatient() {
		 int identificador;
		 if(filaPacientesUrgent.isEmpty()) {
			identificador = filaPacientesNonurgent.get(0).getIdentificador();
			filaPacientesNonurgent.remove(0);
		 }else {
			 identificador = filaPacientesUrgent.get(0).getIdentificador();
			 filaPacientesUrgent.remove(0);
		 }
		 return identificador;
	 }
	 
	 /**
	  * numberPatients retorna o numero de pacientes com a dada urgencia que o medico tem em espera
	  * @param urgency tipo de urgencia da fila de pacientes
	  * @return numberPacientes devolve o numero de pacientes com aquele tipo de urgencia
	  */
	 int numberPatients(UrgencyStatus urgency) {
		 int numberPacientes=0;
		 if(urgency==UrgencyStatus.NONURGENT) {
		 numberPacientes = filaPacientesNonurgent.size();}
		 else {
			 numberPacientes = filaPacientesUrgent.size(); 
		 }
		 return numberPacientes;
	 }
	 
	 /**
	  * forAttendance() retorna uma String com a lista dos pacientes em fila de espera para o medico, 
	  * indicando para cada um também a sua urgencia e tempo de atendimento
	  * @return uma string com a identificacao, tempo de espera e a sua urgencia de cada paciente 
	  * na fila de espera por ordem de chegada
	  * @requires toString()
	  */
	 String forAttendance() {
		 List<Patient> ordemChegada = new LinkedList<>();
		 StringBuilder sb = new StringBuilder();
		 int [] Ids = new int [filaPacientesNonurgent.size() + filaPacientesUrgent.size()];
		 for(int i =0;i<filaPacientesNonurgent.size();i++) {
			 Ids[i] = filaPacientesNonurgent.get(i).getIdentificador();
		 }
		 for(int i =filaPacientesNonurgent.size();i<Ids.length;i++) {
			 Ids[i] = filaPacientesUrgent.get(i-filaPacientesNonurgent.size()).getIdentificador();
		 }
		 
		 Arrays.sort(Ids);
		 for(int i =0;i<Ids.length;i++) {
			 for(int j =0; j<filaPacientesNonurgent.size() && j<filaPacientesUrgent.size();j++) {
				 if(Ids[i] ==filaPacientesNonurgent.get(j).getIdentificador() ) {
					 ordemChegada.add(filaPacientesNonurgent.get(j));
				 }
				 else if (Ids[i] ==filaPacientesUrgent.get(j).getIdentificador() ) {
					 ordemChegada.add(filaPacientesUrgent.get(j));
				 }
			 }
		 }
		 for(int i =0;i<ordemChegada.size();i++) {
			 sb.append(ordemChegada.get(i).toString());
		 }
		 return sb.toString();
	 }

}
