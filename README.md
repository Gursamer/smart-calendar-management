# 📅 Smart Calendar Management System

A modern, full-stack calendar application that seamlessly integrates C++ backend performance with a responsive web interface. Built to showcase full-stack development skills and demonstrate clean architecture principles.

## 🎯 Vision & Portfolio Purpose

This project represents my commitment to building production-ready applications that solve real-world problems. As a featured piece in my online portfolio, it demonstrates:

- **Full-Stack Expertise**: From low-level C++ optimization to modern web technologies
- **Clean Architecture**: Separation of concerns with scalable design patterns
- **User-Centric Design**: Intuitive interface with powerful backend capabilities
- **Best Practices**: Modern development workflows and deployment strategies

## 🚀 Features

### Core Functionality
- **Appointment Management**: Create, read, update, and delete appointments
- **Conflict Detection**: Intelligent scheduling with automatic conflict identification
- **Date/Time Handling**: Robust handling of appointments across different time formats
- **Category Organization**: Categorize appointments for better organization

### Technical Highlights
- **C++ Backend**: High-performance appointment processing and conflict detection
- **RESTful API**: Clean HTTP interface for frontend communication
- **Responsive Design**: Mobile-first web interface
- **Cross-Origin Support**: Seamless frontend-backend integration

## 🛠️ Technology Stack

### Backend
- **C++17**: Core calendar logic with object-oriented design
- **Flask**: Python web framework for REST API
- **CMake**: Cross-platform build system

### Frontend
- **HTML5/CSS3**: Modern, responsive web interface
- **JavaScript**: Dynamic user interactions
- **Fetch API**: Modern asynchronous HTTP requests

### Development Tools
- **Git**: Version control
- **VS Code**: Development environment
- **CORS**: Cross-origin resource sharing

## 📁 Project Structure

```
smart-calendar/
├── backend/
│   ├── app.py                 # Flask REST API
│   ├── calendar.h/cpp        # C++ calendar logic
│   ├── CMakeLists.txt        # C++ build configuration
│   └── main.cpp             # C++ application entry
├── frontend/
│   └── index.html           # Web interface
├── CMakeLists.txt           # Root build configuration
├── calendar.h/cpp         # Core calendar classes
└── README.md               # This file
```

## 🚦 Getting Started

### Prerequisites
- Python 3.7+
- C++17 compatible compiler
- CMake 3.10+

### Installation

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/smart-calendar.git
   cd smart-calendar
   ```

2. **Backend Setup**
   ```bash
   cd backend
   pip install flask flask-cors
   python app.py
   ```

3. **C++ Build (Optional)**
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

4. **Access the Application**
   - Frontend: http://localhost:5000
   - API: http://localhost:5000/appointments

## 🔧 API Endpoints

| Method | Endpoint | Description |
|--------|----------|-------------|
| GET | `/appointments` | Retrieve all appointments |
| POST | `/appointments` | Create new appointment |
| PUT | `/appointments/{id}` | Update existing appointment |
| DELETE | `/appointments/{id}` | Delete appointment |

## 🧪 Testing

### Manual Testing
- Use the web interface to create and manage appointments
- Test conflict detection with overlapping appointments
- Verify date/time handling across different formats

### API Testing
```bash
# Get all appointments
curl http://localhost:5000/appointments

# Add new appointment
curl -X POST http://localhost:5000/appointments \
  -H "Content-Type: application/json" \
  -d '{"title":"Team Meeting","day":"2023-08-15","start":"14:00","end":"15:00"}'
```

## 🎯 Portfolio Integration

This project is specifically designed to showcase:
- **Problem-Solving Skills**: Real-world calendar management challenges
- **Technical Depth**: From algorithms to user experience
- **Code Quality**: Clean, maintainable, and well-documented code
- **Modern Practices**: RESTful design, responsive UI, and CI/CD ready

## 🔄 Future Enhancements

- [ ] User authentication and personal calendars
- [ ] Recurring appointments support
- [ ] Calendar sharing and collaboration
- [ ] Mobile app development
- [ ] Database integration for persistence
- [ ] Advanced filtering and search
- [ ] Calendar import/export functionality

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request. For major changes, please open an issue first to discuss what you would like to change.

## 📄 License

This project is open source and available under the [MIT License](LICENSE).

## 📞 Contact

For questions or collaboration opportunities, please reach out through:
- [LinkedIn](https://linkedin.com/in/yourprofile)
- [GitHub](https://github.com/yourusername)
- [Portfolio](https://yourportfolio.com)

---

*Built with ❤️ for the developer community*
