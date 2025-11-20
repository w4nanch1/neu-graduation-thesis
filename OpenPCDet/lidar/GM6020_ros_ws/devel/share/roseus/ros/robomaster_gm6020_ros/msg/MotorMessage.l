;; Auto-generated. Do not edit!


(when (boundp 'robomaster_gm6020_ros::MotorMessage)
  (if (not (find-package "ROBOMASTER_GM6020_ROS"))
    (make-package "ROBOMASTER_GM6020_ROS"))
  (shadow 'MotorMessage (find-package "ROBOMASTER_GM6020_ROS")))
(unless (find-package "ROBOMASTER_GM6020_ROS::MOTORMESSAGE")
  (make-package "ROBOMASTER_GM6020_ROS::MOTORMESSAGE"))

(in-package "ROS")
;;//! \htmlinclude MotorMessage.msg.html


(defclass robomaster_gm6020_ros::MotorMessage
  :super ros::object
  :slots (_angle _direction ))

(defmethod robomaster_gm6020_ros::MotorMessage
  (:init
   (&key
    ((:angle __angle) 0.0)
    ((:direction __direction) nil)
    )
   (send-super :init)
   (setq _angle (float __angle))
   (setq _direction __direction)
   self)
  (:angle
   (&optional __angle)
   (if __angle (setq _angle __angle)) _angle)
  (:direction
   (&optional (__direction :null))
   (if (not (eq __direction :null)) (setq _direction __direction)) _direction)
  (:serialization-length
   ()
   (+
    ;; float32 _angle
    4
    ;; bool _direction
    1
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float32 _angle
       (sys::poke _angle (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; bool _direction
       (if _direction (write-byte -1 s) (write-byte 0 s))
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float32 _angle
     (setq _angle (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; bool _direction
     (setq _direction (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;;
   self)
  )

(setf (get robomaster_gm6020_ros::MotorMessage :md5sum-) "2c7083ac0cd9749a11a6d1b14ecef597")
(setf (get robomaster_gm6020_ros::MotorMessage :datatype-) "robomaster_gm6020_ros/MotorMessage")
(setf (get robomaster_gm6020_ros::MotorMessage :definition-)
      "float32 angle
bool direction

")



(provide :robomaster_gm6020_ros/MotorMessage "2c7083ac0cd9749a11a6d1b14ecef597")


