import java.util.LinkedList;
import java.util.List;
/**
 * 
 * @author Vasco Maria fc56374
 *
 */
public class EmergencyService {
		 
	private int totalMedicos;
	private Doctor [] medicos;
	private List<Patient> pacientes = new LinkedList<>();
	private List<Doctor> doutorEscolhido = new LinkedList<>();
	private List<Doctor> doutorEscolhido2 = new LinkedList<>();
	
	/**
	 * EmergencyService é um construtor que cria/representa um serviço de emergencia de um hospital onde contem 
	 * os seus medicos num array , onde se introduz no EmergencyService um m que vai ser o numero de medicos desse serviço
	 * de emergencia e onde os medicos ficam indentificados de 1 a m 
	 * @param m numero de medicos que vai ter o serviço de emergencia 
	 * @requires m>1;
	 */
	 EmergencyService(int m){
		 this.totalMedicos = m;
		 this.medicos = new Doctor [m];
		 for(int i=1;i<=m;i++) {
			 medicos[i-1]=  new Doctor(i);
		 }		 
	 }
	 
	 /**
	  * hasDoctor verifica se existe um medico com esse identificador no serviço de emergencia
	  * @param doctorID numero a verificar se é um identificador de um medico que existe no serviço de emergencia
	  * @return true || false
	  * @requires doctorID>0
	  */
	 boolean hasDoctor(int doctorID) {
		 boolean existe = false;
		 for(int i =0 ; i<this.totalMedicos && existe ==false;i++) {
			 if(this.medicos[i].getID() == doctorID) {
				 existe = true;
			 }
		 } return existe;
	 }
	 
	 /**
	  * checkIn regista a entrada de um novo paciente no serviço de emergencia dado o seu grau de 
	  * urgencia e tempo de tratamento
	  * @param urgency tipo de urgencia do novo paciente a ser adicionado no serviço de emergencia
	  * @param consultationTime tempo de tratamento do novo paciente a ser adicionado no serviço de emergencia
	  * @return indetificadorPaciente devolve o identificador desse paciente
	  * @requires consultationTime>0
	  */
	 int checkIn (UrgencyStatus urgency, int consultationTime) {
		 int indetificadorPaciente = pacientes.size()+1;
		 pacientes.add(new Patient(indetificadorPaciente, urgency, consultationTime));
		 return indetificadorPaciente;
	 }
	 
	 /**
	  * hasCheckedIn verifica se ja foi registada a entrada do paciente com o identificador patientID no serviço de emergencia
	  * @param patientID identificador de um suspoto paciente a ser verificado se existe no serviço de emergencia
	  * @return true || false
	  * @requires patientID>0
	  */
	 boolean hasCheckedIn(int patientID) {
		 if(pacientes.size()<patientID) {
			 return false;
		 }else return true;
	 }
	 
	 /**
	  * chooseDoctor() determina o medico a quem sera atribuido o proximo paciente , que vai ser atribuido ao medico 
	  * com menor tempo de espera , caso haja varios com o mesmo tempo de espera o paciente sera atribuido ao menor 
	  * numero de pacientes e ainda em caso de empate sera aquele que tiver menos doentes urgentes por atender
	  * @return devolve a identificacao do medico escolhido
	  */
	 int chooseDoctor() {
		 Doctor medico = medicos[0];
		 doutorEscolhido.add(medico);
		 int docId;
		 for(int i =1 ; i<medicos.length;i++) {
			 if(medico.attendanceTime()>medicos[i].attendanceTime()) {
				 medico=medicos[i];
				 doutorEscolhido.removeAll(doutorEscolhido);
				 doutorEscolhido.add(medico);
			 }
			 
			 else if (doutorEscolhido.get(0).attendanceTime() == medicos[i].attendanceTime()) {
				 doutorEscolhido.add(medicos[i]);
			 }
		 }
		 if(doutorEscolhido.size() == 1) {
			 docId =doutorEscolhido.get(0).getID();
			 doutorEscolhido.removeAll(doutorEscolhido);
			 return docId;
		 }
		 else {
			 Doctor medico2 = doutorEscolhido.get(0);
			 doutorEscolhido2.add(medico2);
			 for(int i =1;i<doutorEscolhido.size();i++) {
				 if(doutorEscolhido2.get(0).numberPatients(UrgencyStatus.NONURGENT)+doutorEscolhido2.get(0).numberPatients(UrgencyStatus.URGENT)
						 > doutorEscolhido.get(i).numberPatients(UrgencyStatus.URGENT)+doutorEscolhido.get(i).numberPatients(UrgencyStatus.NONURGENT)) {
					 medico2 = doutorEscolhido.get(i);
					 doutorEscolhido2.removeAll(doutorEscolhido2);
					 doutorEscolhido2.add(medico2);
				 }
				 
				 else if(doutorEscolhido2.get(0).numberPatients(UrgencyStatus.URGENT)+doutorEscolhido2.get(0).numberPatients(UrgencyStatus.NONURGENT)
						 == doutorEscolhido.get(i).numberPatients(UrgencyStatus.URGENT)+doutorEscolhido.get(i).numberPatients(UrgencyStatus.NONURGENT)) {
					 doutorEscolhido2.add(doutorEscolhido.get(i));
				 }
			 }
			 
			 if(doutorEscolhido2.size() == 1) {
				 docId = doutorEscolhido2.get(0).getID();
				 doutorEscolhido2.removeAll(doutorEscolhido2);
				 return docId;
			 }
			 
			 else {
				 Doctor medico3 = doutorEscolhido2.get(0);
				 for(int i =1;i<doutorEscolhido2.size();i++) {
					 if(medico3.numberPatients(UrgencyStatus.URGENT)>doutorEscolhido2.get(i).numberPatients(UrgencyStatus.URGENT)) {
						 medico3=doutorEscolhido2.get(i);
					 }
				 }
				 return medico3.getID();
			 }
		 }
	 }
	 
	 /**
	  * assignPatient adiciona o paciente a lista de pacientes desse medico consoante a urgencia do paciente 
	  * @param doctorID identificacao do medico
	  * @param patientID identificacao do paciente
	  * @requires hasDoctor(doctorID)  &&  hasCheckedIn(patientID)
	  */
	 void assignPatient(int doctorID, int patientID) {
			for(int i =0;i<pacientes.size();i++) {
				if(pacientes.get(i).getIdentificador()==patientID) {
					medicos[doctorID-1].addPatient(patientID, pacientes.get(i).getTipoUrgencia(), pacientes.get(i).getTempoEsperado());
					i=pacientes.size();
				}
			}					 
	 }
	 
	 /**
	  * getNumberOfDoctors() 
	  * @return devolve o numero de medicos no serviço de urgencia
	  */
	 int getNumberOfDoctors() {
		 return totalMedicos;
	 }
	 
	 /**
	  * totalPatients()
	  * @return devolve o numero de pacientes que permanecem no serviço de urgencia
	  */
	 int totalPatients() {
		 int count=0;
		 for(int i =0; i<medicos.length;i++) {
			 count += medicos[i].numberPatients(UrgencyStatus.URGENT)+medicos[i].numberPatients(UrgencyStatus.NONURGENT);
		 }
		 return count;
	 }
	 
	 /**
	  * attendanceTimeAbove 
	  * @param bound tempo para ser comparado com o tempo dos medicos a atender os seus pacientes
	  * @return devolve uma lista com a identificacao dos medicos cujo o tempo total para atender todos os doentes
	  *  a eles atribuidos é superior a bound
	  *  @requires bound >=0
	  */
	 List<Integer> attendanceTimeAbove(int bound){
		List<Integer> medicoIds = new LinkedList<>();
		for(int i =0;i<medicos.length;i++) {
			if(medicos[i].attendanceTime()> bound)
				medicoIds.add(medicos[i].getID());
		}
		return medicoIds;
	 }
	 
	 /**
	  * minWaitingTime()
	  * @return devolve o tempo minimo de espera que um novo paciente que 
	  * chegue ao serviço levará a começar a ser atendido
	  */
	 int minWaitingTime() {
		 int tempoMin=medicos[0].attendanceTime();
		 for(int i =1;i<medicos.length;i++) {
			 if(tempoMin>medicos[i].attendanceTime()) {
				 tempoMin=medicos[i].attendanceTime();
			 }
		 } return tempoMin;
	 }
	 
	 /**
	  * dischargePatient() determina o paciente com menor tempo de tratamento que está em primeiro 
	  * lugar para ser atendido por um medicos, retira esse paciente da fila desse medico e devolve o numero
	  * ordem desse paciente e ainda se houver varios pacientes possiveis deve retirar e devolver aquele
	  * com menor numero de ordem
	  * @return devolve o numero de ordem desse paciente
	  * @requires totalPatients()>0
	  */
	 int dischargePatient() {
		 List<Integer> PacienteIds = new LinkedList<>();
		 List<Integer> PacienteIs = new LinkedList<>();
		 List<Patient> pacientes2 = new LinkedList<>();
		 for(int i =0;i<medicos.length;i++) {
			 PacienteIds.add(medicos[i].nextToAttend());
		 }
		 
		 
		 for(int i =0;i<PacienteIds.size();i++) {
			 for(int j =0;j<pacientes.size();j++) {
				 if(PacienteIds.get(i) == pacientes.get(j).getIdentificador()) {
					 pacientes2.add(pacientes.get(j));
				 }
			 }
		 }
		 int menor=pacientes2.get(0).getTempoEsperado();
		 PacienteIs.add(0);
		 for(int i =1;i<pacientes2.size();i++) {
			 if(menor>pacientes2.get(i).getTempoEsperado()) {
				 PacienteIs.removeAll(PacienteIs);
				 PacienteIs.add(i);
				 menor=pacientes2.get(i).getTempoEsperado();
			 }
			 else if(menor==pacientes2.get(i).getTempoEsperado()) {
				 PacienteIs.add(i);
			 }
		 }
		
		 if(PacienteIs.size() ==1) {
			 return medicos[PacienteIs.get(0)].dischargePatient(); //Hh
		 }
		 else {
			 int menor2 =pacientes2.get(PacienteIs.get(0)).getIdentificador();
			 int menor3=PacienteIs.get(0);
			 for(int i =1 ;i<PacienteIs.size();i++) {
				 if(menor2>pacientes2.get(PacienteIs.get(i)).getIdentificador()) {
					 menor2=pacientes2.get(PacienteIs.get(i)).getIdentificador();
					 menor3=PacienteIs.get(i);
				 }
			 }
			 return medicos[menor3].dischargePatient();
		 }
		 
	 }
	 
	 /**
	  * toString()
	  * @return uma String de todos os pacientes que cada medico ainda tem para atender por ordem de 
	  * chegada ao hospital
	  */
	  public String toString() {
		 StringBuilder sb = new StringBuilder();
		 for(int i = 0 ;i<this.totalMedicos;i++) {
			 sb.append(medicos[i].forAttendance());
		 }
		 return sb.toString();
	 }
}
