# Supplementary Specification (FURPS+)

## Functionality

_Specifies functionalities that:  
&nbsp; &nbsp; (i) are common across several US/UC;  
&nbsp; &nbsp; (ii) are not related to US/UC, namely: Audit, Reporting and Security._

- Security:
  - Authentication: Every user must be authenticated before accessing the system, though for this phase, this mechanism can be mocked or simulated.
- Other:
  - Barcode Generation: The application has to create barcodes automatically for every sample by integrating with an external API.

## Usability

_Evaluates the user interface. It has several subcategories,
among them: error prevention; interface aesthetics and design; help and
documentation; consistency and standards._

- A rudimentary console-based user interface is acceptable just to demonstrate the system's capabilities.
- The console application ("Console UKLabsMS APP") validates the data field by field and asks for it again immediately when it is invalid.

## Reliability
_Refers to the integrity, compliance and interoperability of the software. The requirements to be considered are: frequency and severity of failure, possibility of recovery, possibility of prediction, accuracy, average time between failures._

- No data should ever be lost if a system failure occurs.
- The platform needs to maintain an annual availability rate higher than 99%.

## Performance
_Evaluates the performance requirements of the software, namely: response time, start-up time, recovery time, memory consumption, CPU usage, load capacity and application availability._

- Boot times for the application must remain under 10 seconds.
- The application needs to guarantee a response time of 5 seconds or less, even during peak load periods.

## Supportability
_The supportability requirements gathers several characteristics, such as:
testability, adaptability, maintainability, compatibility,
configurability, installability, scalability and more._

- Testing:
  - Implementing automated regression tests is highly recommended.
  - The Google Testing Framework is the preferred tool for this task.
- Others:
  - English must be the default language for all project artifacts.

## +

### Design Constraints

_Specifies or constraints the system design process. Examples may include: programming languages, software process, mandatory standards/patterns, use of development tools, class library, etc._

- The architecture must allow for data persistence across various target platforms, which includes NoSQL, relational, and in-memory databases.
  - Currently the data is kept in memory. Controllers and user interfaces only depend on repository interfaces (`IParameterRepository`, `ITestTypeRepository`, `IEmployeeRepository`, `IClientRepository`, `ILaboratoryRepository` and `ITestRepository`), so a relational database implementation can replace the in-memory one without changing them.
- The English language is mandatory for all documentation and project artifacts.

### Implementation Constraints

_Specifies or constraints the code or construction of a system such
such as: mandatory standards/patterns, implementation languages,
database integrity, resource limits, operating system._

- C++ is the mandatory programming language for the core application.
- Developers should preferably use the CLion IDE.
- All source code must be written in English.
- CamelCase must be used to name the identifiers of the source code.

### Interface Constraints
_Specifies or constraints the features inherent to the interaction of the
system being developed with other external systems._

- The system must integrate a third-party API to handle the generation of barcodes for samples.

### Physical Constraints

_Specifies a limitation or physical requirement regarding the hardware used to house the system, as for example: material, shape, size or weight._

- The application must run on a machine with 8 GB of RAM.